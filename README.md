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