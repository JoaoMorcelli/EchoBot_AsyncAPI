#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/ring_buffer.h>
#include <zephyr/random/random.h>

#define UART_DEVICE_NODE DT_CHOSEN(zephyr_shell_uart)

#define LOOP_ITER_MAX_TX 4
#define MAX_TX_LEN       32
#define RX_CHUNK_LEN     32
#define RX_TIMEOUT_MS    100

LOG_MODULE_REGISTER(sample, LOG_LEVEL_INF);

RING_BUF_DECLARE(tx_ring, 128);
RING_BUF_DECLARE(rx_ring, 128);

static const struct device *const uart_dev = DEVICE_DT_GET(UART_DEVICE_NODE);

/* Imprime o que chegou (equivalente ao UART_RX_RDY), após o timeout */
static void rx_work_handler(struct k_work *work)
{
	uint8_t rx[RX_CHUNK_LEN];
	uint32_t n;

	while ((n = ring_buf_get(&rx_ring, rx, sizeof(rx))) > 0) {
		LOG_HEXDUMP_INF(rx, n, "RX_RDY");
	}
}
static K_WORK_DELAYABLE_DEFINE(rx_work, rx_work_handler);

static void uart_isr(const struct device *dev, void *user_data)
{
	while (uart_irq_update(dev) && uart_irq_is_pending(dev)) {
		if (uart_irq_rx_ready(dev)) {
			uint8_t buf[16];
			int n = uart_fifo_read(dev, buf, sizeof(buf));

			if (n > 0) {
				ring_buf_put(&rx_ring, buf, n);
				/* Reinicia o timeout a cada byte recebido */
				k_work_reschedule(&rx_work, K_MSEC(RX_TIMEOUT_MS));
			}
		}
		if (uart_irq_tx_ready(dev)) {
			uint8_t *p;
			uint32_t len = ring_buf_get_claim(&tx_ring, &p, 16);

			if (len == 0) {
				uart_irq_tx_disable(dev);
			} else {
				int n = uart_fifo_fill(dev, p, len);

				ring_buf_get_finish(&tx_ring, n > 0 ? n : 0);
			}
		}
	}
}

int main(void)
{
	bool rx_enabled = false;
	int loop_counter = 0;
	uint8_t num_tx;

	if (!device_is_ready(uart_dev)) {
		LOG_ERR("UART não está pronta");
		return -ENODEV;
	}

	/* Registra o handler de interrupção */
	uart_irq_callback_set(uart_dev, uart_isr);

	while (1) {
		/* A cada loop, envia de 1 a LOOP_ITER_MAX_TX pacotes */
		num_tx = (sys_rand32_get() % LOOP_ITER_MAX_TX) + 1;
		LOG_INF("Loop %d: Sending %d packets", loop_counter, num_tx);

		for (int i = 0; i < num_tx; i++) {
			char msg[MAX_TX_LEN];
			int len = snprintk(msg, sizeof(msg),
					   "Loop %d: Packet: %d\r\n", loop_counter, i);

			if (ring_buf_put(&tx_ring, msg, len) < len) {
				LOG_WRN("TX ring cheio");
			}
			uart_irq_tx_enable(uart_dev);
		}

		/* Alterna o estado do RX */
		if (rx_enabled) {
			uart_irq_rx_disable(uart_dev);
		} else {
			/* Descarta o que ficou na FIFO enquanto o RX estava desligado */
			uint8_t dummy;

			while (uart_fifo_read(uart_dev, &dummy, 1) > 0) {
			}
			uart_irq_rx_enable(uart_dev);
		}
		rx_enabled = !rx_enabled;
		LOG_INF("RX is now %s", rx_enabled ? "enabled" : "disabled");

		loop_counter++;

		/* Espera até a próxima rajada */
		k_sleep(K_SECONDS(5));
	}
}
