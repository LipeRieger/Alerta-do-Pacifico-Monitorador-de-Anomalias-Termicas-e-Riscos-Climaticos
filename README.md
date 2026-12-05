# Monitoramento Oceânico: Temperaturas e El Niño

## Sobre o projeto

Este projeto, desenvolvido em linguagem C para a disciplina de Algoritmos e Programação, simula o monitoramento da temperatura da superfície do mar em diferentes regiões do Oceano Pacífico. Seu objetivo é calcular anomalias de temperatura — diferenças entre a temperatura observada e uma média de referência — e relacioná-las às fases do fenômeno El Niño–Oscilação Sul (ENSO).

O ENSO é um fenômeno climático natural associado a variações periódicas na temperatura da superfície do mar e na circulação atmosférica sobre o Pacífico tropical. Suas principais fases são **El Niño** (aquecimento anômalo), **La Niña** (resfriamento anômalo) e **Neutro**.

> **Importante:** na versão atual, os valores são simulados pelo programa. As temperaturas não são medições reais de boias nem dados obtidos diretamente de uma instituição meteorológica. O projeto é, portanto, um simulador didático de anomalias oceânicas.

## Regiões de monitoramento do Pacífico

A imagem abaixo apresenta as quatro regiões oceânicas utilizadas no acompanhamento das condições do ENSO: Niño 1+2, Niño 3, Niño 3.4 e Niño 4.

![Mapa das regiões Niño 1+2, Niño 3, Niño 3.4 e Niño 4 no Oceano Pacífico equatorial](imagens/regioes_enso.png)

As regiões são faixas geográficas definidas por limites de latitude e longitude:

| Região | Limites aproximados | Característica |
|---|---|---|
| **Niño 1+2** | 0° a 10°S; 90°W a 80°W | Faixa mais próxima da costa oeste da América do Sul. |
| **Niño 3** | 5°N a 5°S; 150°W a 90°W | Abrange o Pacífico equatorial oriental. |
| **Niño 3.4** | 5°N a 5°S; 170°W a 120°W | Região central-oriental usada no cálculo do índice ONI. |
| **Niño 4** | 5°N a 5°S; 160°E a 150°W | Abrange uma parte mais ocidental do Pacífico equatorial. |

As regiões Niño 3, Niño 3.4 e Niño 4 se sobrepõem parcialmente. Elas não representam quatro pontos isolados, mas áreas utilizadas para acompanhar diferentes partes do Pacífico tropical. A região Niño 3.4 é especialmente importante porque é a área de referência do Oceanic Niño Index (ONI), índice tradicionalmente utilizado para acompanhar o ENSO.

## Como o programa funciona

1. O usuário informa quantas regiões/boias deseja simular.
2. O programa reserva dinamicamente memória para armazenar os registros.
3. Para cada registro, cria uma identificação, define uma média histórica de referência e simula uma variação de temperatura.
4. A função `avaliarBoia()` calcula a anomalia:

   **Anomalia = Temperatura atual − Média histórica**
5. Com base na anomalia, o programa atribui uma classificação simplificada.
6. Os resultados são exibidos no terminal e gravados em um arquivo de texto chamado `relatorio_elninho.txt`.
7. Ao final, a memória reservada é liberada.

Na versão atual, todas as regiões utilizam a média histórica de referência de **26,5 °C**. A variação simulada é sorteada entre **−1,5 °C e +2,5 °C**, produzindo temperaturas diferentes em cada execução.

## Classificações utilizadas no programa

O código utiliza um `enum` chamado `FaseENSO` para representar quatro classificações:

| Anomalia calculada | Classificação atribuída pelo código |
|---|---|
| Menor ou igual a −0,5 °C | La Niña |
| Maior que −0,5 °C e menor que +0,5 °C | Neutro |
| De +0,5 °C até menos de +1,5 °C | El Niño Moderado |
| Igual ou superior a +1,5 °C | El Niño Forte |

Esses limites são **regras simplificadas adotadas para a simulação**, não uma declaração oficial de ocorrência ou intensidade de um episódio ENSO.

### Diferença em relação à classificação científica

O acompanhamento tradicional pelo ONI utiliza a anomalia da temperatura da superfície do mar na região Niño 3.4, calculada como média móvel de três meses. Para caracterizar historicamente um episódio de El Niño ou La Niña, a NOAA considera a persistência do limite de +0,5 °C ou −0,5 °C, respectivamente, por pelo menos cinco períodos consecutivos de três meses sobrepostos.

Como referência didática para a intensidade de anomalias quentes, são frequentemente utilizadas as seguintes faixas:

| Anomalia positiva | Intensidade |
|---|---|
| +0,5 °C a +0,9 °C | Fraca |
| +1,0 °C a +1,4 °C | Moderada |
| +1,5 °C a +1,9 °C | Forte |
| +2,0 °C ou mais | Muito forte |

A versão atual do programa agrupa as duas primeiras faixas em “El Niño Moderado” e as duas últimas em “El Niño Forte”. Além disso, classifica cada registro isoladamente, sem calcular médias de três meses ou verificar persistência. Por isso, seus resultados devem ser interpretados como uma **classificação didática da anomalia simulada**, e não como diagnóstico oficial do ENSO. A classificação de La Niña também é simplificada: o código não separa suas intensidades.

## Recursos de programação utilizados

O programa foi elaborado para demonstrar conteúdos estudados na disciplina:

- **Função com passagem por referência:** `avaliarBoia(BoiaOceanica *b)` recebe o endereço de uma estrutura e modifica seus campos diretamente por meio de um ponteiro.
- **Estrutura (`struct`):** `BoiaOceanica` reúne identificação da região, temperatura atual, média histórica, anomalia e fase.
- **Enumeração (`enum`):** `FaseENSO` define as classificações possíveis, facilitando a organização e a leitura do código.
- **Alocação dinâmica de memória:** `malloc()` reserva espaço para a quantidade de registros informada pelo usuário; `free()` libera esse espaço ao final.
- **Manipulação de arquivo texto:** `fopen()`, `fprintf()` e `fclose()` criam e escrevem o relatório `relatorio_elninho.txt`.

### Bibliotecas e outras funções

| Recurso | Finalidade |
|---|---|
| `stdio.h` | Entrada e saída de dados, além de operações com arquivos (`printf`, `scanf`, `FILE`, `fopen`, `fprintf`, `fclose`). |
| `stdlib.h` | Alocação e liberação de memória (`malloc`, `free`) e geração de números pseudoaleatórios (`rand`, `srand`). |
| `time.h` | Fornece `time(NULL)`, usado como semente para variar os números sorteados a cada execução. |
| `sprintf()` | Monta a identificação textual de cada registro. |
| `switch` | Converte o valor do `enum` em uma descrição textual por meio da função `nomeFase()`. |

## Arquivo gerado

Ao executar o programa, é criado o arquivo:

```text
relatorio_elninho.txt
```

O relatório contém, para cada registro, a identificação da região, temperatura atual, média histórica, anomalia calculada e classificação atribuída. Quando a classificação indica aquecimento a partir da faixa definida no código, o relatório também inclui uma mensagem de alerta didática.

## Relação com a resiliência climática

O monitoramento das temperaturas da superfície do mar ajuda a compreender alterações no sistema climático. O El Niño e a La Niña podem influenciar padrões de chuva e temperatura em diferentes partes do mundo, embora seus efeitos variem conforme a região, a estação do ano e a intensidade do fenômeno.

Ao organizar temperaturas, calcular anomalias e gerar relatórios, o projeto demonstra uma forma simplificada de transformar dados ambientais em informações que podem apoiar o acompanhamento de condições climáticas. O programa não realiza previsão meteorológica nem determina riscos locais; ele apresenta uma simulação educacional de conceitos utilizados no monitoramento oceânico.

## Como executar

1. Abra o código-fonte em um compilador C, como o Code::Blocks.
2. Compile e execute o programa.
3. Informe a quantidade de registros que deseja simular.
4. Observe os resultados exibidos no terminal.
5. Consulte o arquivo `relatorio_elninho.txt` gerado na pasta de execução do programa.

## Referências

- NOAA Climate Prediction Center — [Oceanic Niño Index (ONI) e episódios históricos](https://www.cpc.ncep.noaa.gov/products/analysis_monitoring/enso/oni/).
- NOAA Climate Prediction Center — [Glossário de termos e regiões Niño](https://www.cpc.ncep.noaa.gov/products/outreach/glossary.shtml).
- NOAA Climate.gov — [Climate Variability: Oceanic Niño Index](https://www.climate.gov/news-features/understanding-climate/climate-variability-oceanic-nino-index).

---

**Projeto acadêmico — Linguagem C | Algoritmos e Programação | 2026**

