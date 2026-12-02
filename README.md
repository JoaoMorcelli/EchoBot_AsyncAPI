# Etapa 1 - Echo Bot
## Descrição do funcionamento

Baseando-se no exemplo oficial disponibilizado na atividade, o programa consiste em um Echo Bot que, ao receber uma mensagem pelo Serial Monitor, a reenvia de volta.
O comportamento esperado seria o retorno rigorosamente idêntico de qualquer mensagem e/ou caractere enviado pelo Serial Monitor.


## Testes CT1 - Eco Básico

Entrada: "Mensagem 1";

Saída esperada: "Echo: Mensagem 1";

Saída real: "Echo: Mensagem 1";

Critério de aceitação: A saída real foi igual à saída esperada.

Resultado final: Sucesso

<img width = "500" height = "120" alt = "Diagrama" src = "docs\evidence\echo_bot\Eco_basico.png" />

## Testes CT2 - Linha Vazia

Entrada: "";

Saída esperada: "Echo: "

Saída real: "Echo: " ou "";

Quando enviamos uma linha vazia, a saída fica alternando entre as duas mensagens acima.

Critério de aceitação: A saída real foi, em metade das tentativas, igual à saída esperada.

Resultado final: Sucesso parcial

<img width = "500" height = "120" alt = "Diagrama" src = "docs\evidence\echo_bot\Linha_Vazia.png" />

## Testes CT3 - Linha Longa

Entrada: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

Saída esperada: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

Saída real: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcde";

Critério de aceitação: A saída foi diferente da entrada.

Resultado final: Insucesso

<img width = "800" height = "140" alt = "Diagrama" src = "docs\evidence\echo_bot\Linha_Longa.png" />

## Implementação das correções

Depois de realizar os testes no código disponibilizado, nos propusemos a fazer algumas alterações para melhorá-lo. 

A primeira alteração feita foi em relação a mensagens longas. Como evidenciado nos testes, caso a mensagem seja longa ela acaba sendo truncada. Esse limite de caracteres é definido em "#define MSG_SIZE", e no código esse limite estava inicialmente em 32. Assim, nos aumentamos o limite para 41 (são 40 caracteres visíveis, pois 1 é o marcador de fim de linha) e adicionamos um aviso de que houve truncamento para melhor identificação.

Outra alteração foi em relação à inconsistência ao apenas apertar 'enter'. No código original, as duas condições (ser 'enter' e ter texto no buffer) estavam unidas em um único if. Quando você apertava 'enter' com o buffer vazio, essa condição falhava e o programa caía no else if, salvando o próprio 'enter' dentro do buffer como se fosse um caractere de texto — o que depois gerava o 'Echo: ' vazio. Assim, no novo código os dois if foram separados, impedindo que apenas o 'enter' chegue ao else if e seja gravado no buffer. Assim, linhas vazias não são ecoadas pelo código.

Em adição a isso, traduzimos todas as mensagens enviadas na porta serial para português, tornando mais fácil nossa compreensão.

## Testes CT4 - Linha Vazia

Entrada: "";

Saída esperada: ""

Saída real: "";

Critério de aceitação: A saída real foi, em todas as tentativas, nula, como esperado da nova iteração do código.

Resultado final: Sucesso

<img width = "1000" height = "600" alt = "Diagrama" src = "docs\evidence\echo_bot\Linha_Vazia_atualizado.png" />

## Testes CT5 - Linha Longa

Entrada: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

Saída esperada: "Eco: ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn / Aviso: mensagem foi truncada para 40 caracteres.";

Saída real: "Eco: ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmn / Aviso: mensagem foi truncada para 40 caracteres.";

Critério de aceitação: A saída foi diferente da entrada, mas conforme esperado pela limitação de caracteres, e a mensagem de aviso apareceu com sucesso.

Resultado final: Sucesso

<img width = "800" height = "90" alt = "Diagrama" src = "docs\evidence\echo_bot\Linha_Longa_atualizado.png" />

## Diagrama de Sequência

<img width = "400" height = "600" alt = "Diagrama" src = "docs\sequence-diagrams\echo_bot\Diagrama_EcoBot.png" />


# Etapa 2 - Async API (Transmissão/recepção assíncrona)
## Descrição do funcionamento

Baseando-se no exemplo oficial disponibilizado na atividade, o programa consiste na transmissão e recepção assíncrona entre pacotes, cuja quantidade é gerada de forma aleatória entre 1 e 4 a cada 5 segundos, com o Rx sendo ligado e desligado, também, de 5 em 5 segundos.

## Implementação

Ao tentar usar diretamente o código de exemplo, percebemos que não isso não era possível, já que a placa que utilizamos não suporta tal funcionalidade. Por esse motivo, ao tentar rodar o código do exemplo, foram exibidas mensagens de erro no monitor serial.

<img width = "600" height = "200" alt = "Diagrama" src = "docs\evidence\async_api\Erro.png" />

Para contornar tal limitação, com auxílio da inteligência artificial fizemos um código com comportamento equivalente usando estruturas já utilizadas nessa disciplina, como interrupções e o buffer circular. 

## Testes CT1 - Transmissão de pacotes a cada 5 segundos

Entrada: Não é necessária nenhuma entrada externa;

Saída esperada: A cada iteração do código, espera-se que sejam enviados pacotes, em quantidade que varia de 1 ao valor definido em "LOOP_ITER_MAX_TX". Isso deve vir no formato "Loop X: Packet: Y" para cada pacote e "Loop X: Sending Y packets" a cada final de geração dos pacotes.;

Saída real disponível em: *docs/evidence/async_api/teste_transmissao_pacotes*
```
Loop 0: Packet: 0
Loop 0: Sending 1 packets
```

Critério de aceitação: A saída real foi igual à saída esperada.

Resultado final: Sucesso

## Testes CT2 - Recepção

Entrada: Envio de uma frase conhecida em hexadecimal no terminal após o Log indicar "RX is now enabled". Foi usada a entrada "6a 6f 61 6f 20 20 20 20 66 61 76 61 74 6f 20 20 6a 6f 61 6f 20 20 20 20 63 61 72 76 61 6c 68 6f".

Saída esperada: Deve ser impresso com o código RX_RDY exatamente os bytes da frase enviada, ao lado da tradução correspondente no código ASCII "joao favato" e "joao carvalho".

Saída real disponível em: *docs/evidence/async_api/teste_recepcao*
```
20 20 20 20 6a 6f 61 6f |66 61 76 61 74 6f 20 20 |    joao favato  
20 20 20 20 6a 6f 61 6f |63 61 72 76 61 6c 68 6f |    joao carvalho
```

Critério de aceitação: Todos os bytes bem como suas respectivas traduções foram mostrados sem erros.

Resultado final: Sucesso

## Testes CT3 - Verificação do tempo de 5 segundos

Entrada: Não é necessária nenhuma entrada externa;

Saída esperada: Intervalos de aproxidamente 5 segundos listados nos timestamps a cada ciclo do código;

Saída real disponível em: *docs/evidence/async_api/teste_verificacao_tempo*
```
[00:00:00.000,000] <inf> sample: Loop 0: Sending 1 packets
[00:00:00.000,000] <inf> sample: RX is now enabled
Loop 1: Packet: 0
Loop 1: Packet: 1
Loop 1: Packet: 2
[00:00:05.000,000] <inf> sample: Loop 1: Sending 3 packets
[00:00:05.000,000] <inf> sample: RX is now disabled
Loop 2: Packet: 0
Loop 2: Packet: 1
[00:00:10.000,000] <inf> sample: Loop 2: Sending 2 packets
[00:00:10.001,000] <inf> sample: RX is now enabled
Loop 3: Packet: 0
Loop 3: Packet: 1
[00:00:15.001,000] <inf> sample: Loop 3: Sending 2 packets
[00:00:15.001,000] <inf> sample: RX is now disabled
Loop 4: Packet: 0
[00:00:20.001,000] <inf> sample: Loop 4: Sending 1 packets
[00:00:20.001,000] <inf> sample: RX is now enabled
Loop 5: Packet: 0
Loop 5: Packet: 1
Loop 5: Packet: 2
Loop 5: Packet: 3
[00:00:25.001,000] <inf> sample: Loop 5: Sending 4 packets
[00:00:25.002,000] <inf> sample: RX is now disabled
Loop 6: Packet: 0
```

Critério de aceitação: Diferenças entre ciclos consecutivos dentro de uma tolerância de 50 ms.

Resultado final: Sucesso

## Diagrama de sequência

<img width = "450" height = "700" alt = "Diagrama" src = "docs\sequence-diagrams\async_api\Diagrama_async_api.png" />

# Conclusões da dupla

* O que deu certo?

Conseguimos, com sucesso, interpretar os códigos-base fornecidos e utilizar como base para a implementação dos demais códigos e testes solicitados, tanto para o echo bot quanto para o API assíncrono.

* O que foi mais desafiador?

A parte mais desafiadora foi, sem dúvidas, lidar com o erro apresentado em "Implementações" da Etapa 2.
Como o microcontrolador usado não possui suporte para realizar a função que estávamos tentando utilizar, nosso programa não funcionava, mas o código rodava sem problemas, pois não havia nenhum erro de sintaxe e/ou em bibliotecas.