# boias-inteligentes-wowki

Autores 
ESPU1

Juan Silva Ribeiro - RM 574190 

 Murilo Ribeiro Vasconcellos - RM 569614 

 Daniel Muniz Campos de Lima - 573683 

## Estrutura do Circuito

O Ocean Sentinel utiliza uma placa ESP32 como unidade central de processamento, responsável por coletar dados dos sensores, calcular o Índice de Risco de Acúmulo (IRA) e acionar dispositivos visuais e sonoros de alerta.

### Sensores de Entrada

Sensor Ultrassônico HC-SR04

* Simula a detecção de resíduos flutuantes na superfície do oceano.
* Quanto menor a distância detectada, maior o fator de detecção (FD).

**Potenciômetro**

* Simula o comportamento das correntes marítimas.
* Permite representar correntes dispersivas, neutras ou convergentes.

Sensor LDR

* Simula a turbidez da água.
* Valores menores representam maior concentração de partículas suspensas.

Sensor NTC

* Realiza a leitura da temperatura da água.
* Os dados são exibidos no display OLED e no monitor serial.

---

### Dispositivos de Saída

Display OLED SSD1306

* Exibe informações em tempo real:

  * Valor do IRA
  * Status da região
  * Temperatura medida

Anel NeoPixel (16 LEDs)

* Representa visualmente o nível de risco.
* Quanto maior o risco, mais LEDs são acesos.

LEDs Indicadores

* Verde → Baixo risco
* Amarelo → Risco moderado
* Azul → Risco alto
* Vermelho → Operação recomendada

Servo Motor

* Simula o posicionamento de equipamentos de monitoramento ou coleta.
* O ângulo varia conforme o nível de risco identificado.

Buzzer

* Acionado apenas em situações críticas.
* Indica necessidade imediata de intervenção.

---

## Funcionamento da Solução

O sistema realiza continuamente a leitura dos sensores embarcados na boia inteligente.

Os dados coletados são convertidos em fatores de risco:

* FD → Fator de Detecção de Resíduos
* FC → Fator de Corrente Marítima
* FT → Fator de Turbidez
* FH → Fator Histórico
* FCO → Fator Costeiro

A soma desses fatores gera o Índice de Risco de Acúmulo (IRA), que representa a probabilidade de concentração de resíduos em determinada região monitorada.

Conforme o resultado obtido:

* O display OLED apresenta as informações da análise.
* LEDs e NeoPixel indicam visualmente o nível de risco.
* O servo motor altera sua posição.
* O buzzer é acionado em situações críticas.

---

## Componentes Utilizados

| Componente           | Função                             |
| -------------------- | ---------------------------------- |
| ESP32 DevKit V4      | Controle principal                 |
| HC-SR04              | Detecção de resíduos               |
| Potenciômetro        | Simulação das correntes            |
| Sensor LDR           | Simulação da turbidez              |
| Sensor NTC           | Temperatura da água                |
| OLED SSD1306         | Exibição dos dados                 |
| NeoPixel Ring        | Indicador visual do IRA            |
| Servo Motor          | Simulação de mecanismo de resposta |
| Buzzer               | Alerta sonoro                      |
| LEDs RGB individuais | Indicação de status                |

---

## Objetivo da Solução

O Ocean Sentinel é uma boia inteligente inspirada em sistemas reais de monitoramento oceânico e no uso de dados espaciais, como os fornecidos pelo satélite Sentinel-3. A solução busca auxiliar na identificação de áreas com potencial acúmulo de resíduos marinhos por meio da combinação de sensores ambientais e um modelo de cálculo de risco, apoiando ações de monitoramento e limpeza dos oceanos.

### ao adotar sua boia no site 

leia:
*as boias sao apenas para monitoramento não são controlaveis 
*para comunidade costeira deve ser necessario o uso do programa phyton calculadora IRA
*os status e saúde da boia devem ser acompanhadas pelo usuario e relatada para a plataforma 