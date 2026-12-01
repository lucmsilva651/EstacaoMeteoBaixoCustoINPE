# Estação Meteorológica de Baixo Custo

Projeto desenvolvido no contexto de um curso do CPTEC/INPE. O repositório reúne o sketch Arduino, o esquema elétrico, uma amostra de dados e um documento de comparação entre a estação de baixo custo e uma estação Romiotto.

Este material registra um projeto educacional e experimental. Não representa um produto oficial do CPTEC/INPE nem uma estação calibrada para uso operacional. A participação no curso é o contexto do trabalho; não implica endosso institucional.

## O que há neste repositório

- [`codigo/codigo.ino`](codigo/codigo.ino): firmware para Arduino.
- [`esquematica.png`](esquematica.png): esquema elétrico fornecido com o projeto.
- [`DADOS.CSV`](DADOS.CSV): amostra de 20 registros de temperatura, umidade relativa e pressão, coletados entre 11:20 e 14:30 em 28/11/2026. O arquivo usa ponto e vírgula como separador e vírgula decimal.
- [`Comparação Romiotto vs Baixo Custo.pdf`](Comparação%20Romiotto%20vs%20Baixo%20Custo.pdf): versão PDF do material comparativo disponibilizado.

O arquivo-fonte `.docx` não faz parte do repositório.

## Componentes indicados pelo código

- Arduino com pinos compatíveis com a configuração do sketch;
- sensor HTU21D para temperatura e umidade;
- sensor BMP180 para pressão;
- módulo RTC DS3231;
- módulo de cartão SD;
- buzzer passivo conectado ao pino 8.

O sketch usa `SD_CS_PIN = 10`, registra o cabeçalho `data_hora,temp_C,umid_pct,press_hPa` e tenta gravar uma leitura a cada dez minutos. A biblioteca `Adafruit_BMP085` dá suporte ao BMP180 usado pelo código.

## Dependências do Arduino

Instale pelo Library Manager da Arduino IDE:

- Adafruit HTU21DF Library;
- Adafruit BMP085 Library;
- RTClib (Adafruit);
- Wire, SPI e SD, incluídas no pacote da placa.

Abra `codigo/codigo.ino`, selecione a placa e a porta corretas e compile. Confirme a compatibilidade elétrica dos módulos com a placa escolhida antes de ligar o circuito.

## Relógio e intervalo de coleta

Por padrão, `SET_RTC_TIME` e `TEST_MODE` são `false`. O RTC deve estar com data e hora corretas antes da coleta. Para acertá-lo uma vez com a data e hora da compilação, defina `SET_RTC_TIME = true`, carregue o sketch e depois volte a opção para `false` e carregue novamente. A hora da compilação não é uma fonte automática de sincronização contínua.

Em modo normal, o código procura registrar quando o minuto do RTC é divisível por 10. Em modo de teste, o intervalo configurado é de 10 segundos, mas a condição de disparo verifica `now.second() % 30 == 0`; portanto, na prática, as leituras de teste ocorrem a cada 30 segundos. O buzzer toca por 10 segundos após uma gravação bem-sucedida no cartão.

## Formato dos dados

O sketch grava `dados.csv` com vírgulas entre colunas e ponto decimal nos números. Já a amostra entregue em `DADOS.CSV` usa ponto e vírgula e vírgula decimal, formato comum em configurações regionais brasileiras. Os dois formatos não são idênticos e não devem ser concatenados sem conversão. A amostra é mantida como fornecida; este repositório não afirma que ela tenha sido produzida pelo sketch nesta versão.

O código ainda não valida explicitamente leituras inválidas do BMP180 nem informa falha na inicialização de todos os periféricos antes de continuar. Verifique os dados e o hardware em bancada antes de usar os registros em análises.

## Licença e atribuição

Nenhuma licença de reutilização foi informada nos arquivos recebidos. Até que os autores definam uma licença, todos os direitos permanecem reservados; a publicação deste repositório não concede automaticamente permissão para reutilizar ou redistribuir seu conteúdo. Menções a CPTEC/INPE identificam somente o contexto educacional relatado para o projeto.
