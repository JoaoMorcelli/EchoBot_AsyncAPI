## Descrição do funcionamento

Baseando-se no exemplo oficial disponibilizado na atividade, o programa consiste em um Echo Bot que, ao receber uma mensagem pelo Serial Monitor, a reenvia de volta.
O comportamento esperado seria o retorno rigorosamente idêntico de qualquer mensagem e/ou caractere enviado pelo Serial Monitor.


## Testes CT1 - Eco Básico

Entrada: "Mensagem 1";

Saída esperada: "Echo: Mensagem 1";

Saída real: "Echo: Mensagem 1";

Critério de aceitação: A saída real foi igual à saída esperada.
Resultado final: Sucesso

Evidência disponível em: *docs/evidence/echo_bot/Eco_basico.png*

## Testes CT2 - Linha Vazia

Entrada: "";

Saída esperada: "Echo: "

Saída real: "Echo: " ou "";

Quando enviamos uma linha vazia, a saída fica alternando entre as duas mensagens acima.

Critério de aceitação: A saída real foi, em metade das tentativas, igual à saída esperada.
Resultado final: Sucesso parcial

Evidência disponível em: *docs/evidence/echo_bot/Linha_Vazia*

## Testes CT3 - Linha Longa

Entrada: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

Saída esperada: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

Saída real: "ABCDEFGHIJKLMNOPQRSTUVWXYZabcde";

Critério de aceitação: A saída foi diferente da entrada.
Resultado final: Insucesso

Evidência disponível em: *docs/evidence/echo_bot/Linha_Longa*