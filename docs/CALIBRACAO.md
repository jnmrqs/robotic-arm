# Braço robótico: guia de calibração

Este guia explica como calibrar o braço para a Torre de Hanói de 2 discos, usando o Serial Monitor.
A calibração é gravada na EEPROM do Arduino, sem precisar recompilar.

## Antes de começar

**Alimentação**

- Ligue os servos na fonte externa de 5 V, **não** no pino 5V do Nano.
- Ligue o GND da fonte ao GND do Nano.
- Quatro servos SG92R podem passar de 1 A em pico.

**Segurança**

- Ao ligar ou reiniciar a placa, os servos **saltam** para a posição inicial. Esse salto não pode ser
  interrompido, então deixe o braço livre.
- Envie `parar` + Enter para interromper um movimento.
- `parar` é uma parada por software. Tenha um interruptor na alimentação dos servos.
- Se um servo zumbir ou travar contra a estrutura, afaste-o com `passo` ou corte a energia.

## Pinagem

| Pino | Junta    | Função                  |
|------|----------|-------------------------|
| D4   | base     | Gira entre as torres    |
| D5   | ombro    | Sobe e desce o braço    |
| D6   | cotovelo | Estende e recolhe       |
| D7   | garra    | Abre e fecha            |

Esta é a pinagem de fábrica.

### Mudar a pinagem pelo Serial

```
set pino.base 8
salvar
```

Depois **reinicie a placa**: o novo pino só passa a valer na partida.

- Pinos aceitos: 2 a 13 e A0 a A5. D0 e D1 são do Serial; A6 e A7 não servem para servo.
- Cada junta precisa de um pino diferente. Para trocar duas juntas de lugar, passe uma delas por um
  pino livre:

  ```
  set pino.base 8
  set pino.ombro 4
  set pino.base 5
  salvar
  ```

- Os nomes são `pino.base`, `pino.ombro`, `pino.cotovelo` e `pino.garra`.
- `listar` mostra o que está configurado, que só é o que está em uso depois de reiniciar.
- `padrao` seguido de `salvar` também volta a pinagem para D4 a D7.
- Religue os fios somente com a placa e os servos desligados.
- Evite o D13: o LED e o bootloader usam esse pino e o servo pode se mexer ao reiniciar.

## Conectar

```sh
pio run -t upload
pio device monitor
```

Se o upload falhar com `not in sync`, troque para `board = nanoatmega328new` no `platformio.ini`.

O monitor usa 9600 baud. Digite um comando por linha, em minúsculas, e aperte Enter.

> **Atenção:** abrir o monitor serial normalmente reinicia o Nano. Tudo que não foi gravado com
> `salvar` é perdido.

## Servos parados

Meio segundo depois do último movimento, o sinal da base, do ombro e do cotovelo é cortado, para que
não fiquem tremendo ou se mexendo sozinhos. A **garra continua energizada** para não soltar o disco.
Sem sinal, os outros servos **não fazem força**:

- O braço pode ceder com o próprio peso.
- Não mova o braço com a mão: no próximo comando o servo volta de uma vez para o último ângulo.
- Se o braço ceder, envie `segurar` para manter o torque. `relaxar` volta ao padrão. A escolha vale
  até reiniciar.
- Depois de um `parar`, os servos continuam energizados até o próximo comando.

## Comandos usados na calibração

| Comando | O que faz |
|---------|-----------|
| `ajuda` | Lista os comandos |
| `p` ou `status` | Mostra os ângulos atuais |
| `mover <junta> <ângulo>` | Move a junta, ex.: `mover ombro 90` |
| `b90`, `o90`, `c120`, `g110` | Atalhos para mover |
| `passo <junta> <valor>` | Ajuste fino, ex.: `passo base -2` |
| `capturar <alvo>` | Guarda a posição atual |
| `set <nome> <valor>` | Altera um item, ex.: `set vel 30` |
| `listar` | Mostra toda a configuração |
| `inicio` | Vai para a posição inicial |
| `salvar` | Grava na EEPROM |
| `carregar` | Volta ao que está gravado |
| `padrao` | Volta aos valores do `config.hpp` |
| `hanoi` | Executa a Torre de Hanói |
| `parar` | Parada de emergência |
| `relaxar` | Corta o sinal dos servos quando parados (padrão) |
| `segurar` | Mantém o torque quando parados |

Juntas: `base`, `ombro`, `cotovelo`, `garra` (ou `b`, `o`, `c`, `g`).

## Guia pelo Serial (`configurar`)

`configurar` percorre as posições da Torre de Hanói, uma por vez. Para refazer só uma parte, use
`configurar poses`, `configurar torres`, `configurar garra`, `configurar niveis` ou `configurar acima`.

O guia **não move o braço**: posicione com os comandos de sempre e envie:

- `ok`: guarda a posição atual e vai para o próximo passo.
- `pular`: mantém o valor que já existe.
- `voltar`: volta um passo.
- `sair`: encerra o guia (o que já foi capturado continua valendo).

No fim, envie `salvar`. Os limites e a velocidade não fazem parte do guia (veja o passo 1 abaixo).

## Passo a passo

Faça nesta ordem e **sem os discos** até o passo 4.

### 1. Velocidade e limites

Deixe o movimento mais lento durante a calibração (o número é o tempo em ms por grau):

```
set vel 30
```

Os limites de fábrica são:

| Junta    | Mínimo | Máximo |
|----------|--------|--------|
| base     | 0      | 180    |
| ombro    | 40     | 140    |
| cotovelo | 60     | 160    |
| garra    | 90     | 180    |

Mova cada junta aos poucos com `passo <junta> 5` e `passo <junta> -5`. Se a estrutura encostar antes
do limite, aperte o limite:

```
set cotovelo.max 150
```

A resposta `(limitado)` indica que o ângulo pedido passa do limite. Só amplie um limite se tiver
certeza de que há folga mecânica.

### 2. Pose elevada

É a pose com o braço levantado e recolhido, usada para girar a base. Posicione ombro e cotovelo de
modo que o braço passe **por cima das torres e dos discos**:

```
mover ombro 70
mover cotovelo 130
capturar elevado
```

### 3. Posição inicial

É a pose de repouso e de partida. Escolha uma posição em que o braço não encoste em nada:

```
mover base 90
mover ombro 70
mover cotovelo 130
capturar inicial
```

### 4. Torres

Com o braço na pose elevada, gire a base até ficar alinhada com cada torre:

```
mover base 160
passo base -2
capturar torre 1
```

Repita para `capturar torre 2` e `capturar torre 3`.

### 5. Garra

Coloque um disco entre os dedos. Abra o suficiente para passar pelo disco:

```
mover garra 110
capturar aberta
```

Feche aos poucos até segurar o disco com firmeza:

```
passo garra 5
capturar fechada
```

Não continue fechando depois que o disco estiver preso: o servo fica forçando e esquenta.

### 6. Níveis da pilha

- **Nível 0:** altura do disco de baixo.
- **Nível 1:** altura de um disco em cima de outro.

Os pinos não ficam à mesma distância do eixo do braço, então **cada torre tem os seus níveis**: são
6 poses de ombro e cotovelo. O comando é `capturar nivel <torre> <nivel>`.

Posições dos pinos na base de 22 x 29,5, a partir do canto inferior esquerdo, no formato (x; y),
com x ao longo do lado de 29,5:

| Torre | Posição |
|-------|---------|
| 1 | (2,3; 8) |
| 2 | (15; 18) |
| 3 | (27,3; 3) |

Posicione a base em uma torre, vá para a pose elevada e desça **primeiro o cotovelo, depois o
ombro**, que é a ordem usada pela sequência automática. Os ângulos abaixo são só um exemplo:

```
mover cotovelo 115
mover ombro 100
capturar nivel 1 0
```

Volte para a pose elevada (primeiro o ombro, depois o cotovelo), coloque o segundo disco e capture
`capturar nivel 1 1`. Repita nas torres 2 e 3.

Na **torre 2** os níveis têm outro significado, porque ela só recebe o disco menor:

- **Nível 0** (`capturar nivel 2 0`): onde o `hanoi 3` pega o disco.
- **Nível 1** (`capturar nivel 2 1`): onde o `hanoi 1` larga o disco.

Capture os dois com o disco menor sozinho no pino da torre 2.

### 6b. Acima do pino

Depois de pegar um disco, o braço sobe e **fica no alto do pino**, com o disco já fora dele. Só
então recua para a pose elevada e gira a base. Cada torre tem a sua pose: `capturar acima <torre>`.

Desça até um nível da torre, feche a garra no disco e suba **primeiro o ombro, depois o cotovelo**,
que é a ordem usada pela sequência automática, até o disco sair do pino:

```
mover ombro 85
mover cotovelo 120
capturar acima 1
```

Repita nas torres 2 e 3, ou use `configurar acima`. Sem calibrar, a pose acima do pino é igual à
pose elevada, e o braço recua logo depois de pegar o disco, como antes.

Quem já tinha os níveis gravados não os perde: eles são copiados para as três torres, e basta
recapturar as que não alinharem.

### 7. Gravar

```
listar
salvar
```

Confira os valores no `listar` e anote-os, caso precise recuperá-los.

### 8. Testar

Coloque os dois discos na torre 1, com o **menor em cima**. Deixe a mão no interruptor e envie:

```
hanoi
```

Há uma contagem antes de começar (3 segundos por padrão). Qualquer texto cancela. Durante o
movimento, use `parar`.

A sequência é:

1. Disco menor: torre 1 para torre 2.
2. Disco maior: torre 1 para torre 3.
3. Disco menor: torre 2 para torre 3.

Para executar um movimento por vez, use `hanoi 1`, `hanoi 2` e `hanoi 3`, nessa ordem. Cada um tem a
sua contagem, termina na posição inicial e espera os discos onde o movimento anterior os deixou. O
braço não confere onde os discos estão.

Depois de um `parar`, o braço fica onde está e continua energizado. Antes de enviar `inicio` ou
`hanoi`, confira se o caminho está livre e recoloque os discos na torre 1.

## Regular a compensação do `co`

O comando `co140` leva o cotovelo a 140° e move o ombro no sentido contrário. `co.comp` define quanto
o ombro anda, em porcentagem do que o cotovelo anda: com 100 os dois andam igual; com 90, o
cotovelo anda 10° e o ombro 9°.

1. Vá para uma posição de partida e faça um movimento grande o bastante para ver o erro, ex.: `co150`.
2. Se o ombro compensou demais, diminua: `set co.comp 90`. Se compensou de menos, aumente:
   `set co.comp 110`.
3. Volte à mesma posição de partida e repita até ficar certo.
4. Grave com `salvar`.

Muitos movimentos pequenos seguidos acumulam arredondamento. Compare sempre com movimentos a partir
da mesma posição.

## Executar automaticamente ao ligar

Só ative depois de testar bem:

```
set auto 1
salvar
```

Para desativar: `set auto 0` e `salvar`. A contagem pode ser aumentada, por exemplo
`set pausa.seguranca 5000`.

## Todos os itens do `set`

| Nome | Descrição | Faixa |
|------|-----------|-------|
| `base.min`, `base.max` | Limites da base | 0 a 180 |
| `ombro.min`, `ombro.max` | Limites do ombro | 0 a 180 |
| `cotovelo.min`, `cotovelo.max` | Limites do cotovelo | 0 a 180 |
| `garra.min`, `garra.max` | Limites da garra | 0 a 180 |
| `inicial.base`, `inicial.ombro`, `inicial.cotovelo` | Posição inicial | 0 a 180 |
| `garra.aberta`, `garra.fechada` | Posições da garra | 0 a 180 |
| `elevado.ombro`, `elevado.cotovelo` | Pose elevada | 0 a 180 |
| `torre1`, `torre2`, `torre3` | Ângulo da base em cada torre | 0 a 180 |
| `t1.n0.ombro`, `t1.n0.cotovelo` | Torre 1, disco de baixo (idem `t2`, `t3`) | 0 a 180 |
| `t1.n1.ombro`, `t1.n1.cotovelo` | Torre 1, disco de cima (idem `t2`, `t3`) | 0 a 180 |
| `t1.acima.ombro`, `t1.acima.cotovelo` | Torre 1, acima do pino após pegar o disco (idem `t2`, `t3`) | 0 a 180 |
| `t2.n0.*`, `t2.n1.*` | Torre 2: onde o `hanoi 3` pega (`n0`) e onde o `hanoi 1` larga (`n1`) | 0 a 180 |
| `vel` | Milissegundos por grau (maior = mais lento) | 1 a 100 |
| `pausa.garra` | Pausa após abrir ou fechar (ms) | 0 a 5000 |
| `pausa.partida` | Pausa após ligar os servos (ms) | 0 a 10000 |
| `pausa.seguranca` | Contagem antes da sequência (ms) | 1000 a 30000 |
| `auto` | Executa a sequência ao ligar | 0 ou 1 |
| `co.comp` | Compensação do ombro no `co` (%) | 0 a 200 |
| `pino.base`, `pino.ombro`, `pino.cotovelo`, `pino.garra` | Pino de cada servo (vale após reiniciar) | 2 a 13, A0 a A5 |

## Problemas comuns

| Sintoma | O que verificar |
|---------|-----------------|
| `Comando invalido` | Minúsculas, espaços e número junto no atalho (`b120`) |
| `(limitado)` | O ângulo passa do limite da junta |
| Servos tremem ou o Nano reinicia | Fonte fraca ou GND não compartilhado |
| Valores sumiram | Faltou `salvar` antes de reiniciar |
| Editei o `config.hpp` e nada mudou | A EEPROM tem prioridade: envie `padrao` e `salvar` (apaga a calibração) |
