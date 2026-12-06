# Testspecifikation (Kajus + Hugo)

## Så testar vi

- Bygg med `make` (-O3) och kör med `dtekv-run main.bin`.
- Tester som skriver i konsolen eller använder displayerna körs på kortet (utan skärm).
  Tester där man måste se bilden körs i emulatorn. Tider och FPS tar vi bara från kortet.
- Spelaren startar på (1.5, 1.5) och tittar åt höger (+x).
- Switch 7 uppe vid start = avståndstest. Switch 8 uppe vid start = prestandamätning.
- Fyll i **Resultat** med OK eller FEL (och vad som hände).

## 1. Krav

| # | Testar | Gör så här | Förväntat | Resultat |
|---|---|---|---|---|
| K1 | 3D-vy | Starta med SW9 nere | Väggar syns, mörkgrått tak, grått golv | OK |
| K2 | Gå framåt | SW3 uppe + tryck på knappen | Spelaren går framåt | OK |
| K3 | Gå bakåt | SW2 uppe + tryck på knappen | Spelaren går bakåt | OK |
| K4 | Svänga | SW1 uppe, sedan SW0 uppe | Svänger vänster, sedan höger | OK |
| K5 | Kollision | Gå rakt mot en vägg | Spelaren stannar vid väggen | OK |
| K6 | Färger | Titta på olika väggar | Röd, grön och blå vägg. Väggar mot nord/syd är mörkare | OK |
| K7 | Byta vy | Flytta SW9 upp och ner | Byter mellan kartvy och 3D-vy | OK |
| K8 | FPS | Titta på displayerna i 3D-vyn och i kartvyn | Visar ett tal som stämmer med hur snabbt bilden uppdateras | OK på kortet: 3D 9 FPS, kartvy med strålar 15 FPS |

## 2. Raycasting med kända avstånd

Starta med **SW7 uppe**. Programmet skjuter mittstrålen från (1.5, 1.5) åt fem håll och
skriver ut avståndet gånger 100. Rätt svar är uträknat för hand från kartan i `map.c`.

| # | Riktning | Vägg som ska träffas | Förväntat | Resultat |
|---|---|---|---|---|
| R1 | höger (+x) | vägg vid x = 6 | 450 | OK (450, kortet) |
| R2 | vänster (−x) | vägg vid x = 0 | 50 | OK (50, kortet) |
| R3 | ner (+y) | vägg vid y = 5 | 350 | OK (350, kortet) |
| R4 | upp (−y) | vägg vid y = 0 | 50 | OK (50, kortet) |
| R5 | diagonalt | exakt i hörnet (3, 3) | 212 | OK (212, kortet) |
| R6 | kartvy med strålar | SW9 uppe, sväng runt | De gröna linjerna slutar precis vid väggarna | OK |

## 3. Hörnfall

| # | Testar | Gör så här | Förväntat | Resultat |
|---|---|---|---|---|
| H1 | Gå in i ett hörn | Gå snett in i hörnet vid startpositionen | Spelaren stannar, hamnar aldrig i väggen och kan gå därifrån | OK |
| H2 | Stråle exakt mellan två rutor | Test R5 ovan | Ingen krasch, avstånd 212 | OK (kortet) |
| H3 | Framåt och bakåt samtidigt | SW2 + SW3 uppe + knappen | Spelaren står i stort sett still | OK |
| H4 | Vänster och höger samtidigt | SW0 + SW1 uppe | Spelaren svänger inte | OK |
| H5 | Knapp utan switch | Tryck på knappen, SW2 och SW3 nere | Inget händer | OK |
| H6 | Byta vy medan man går | Gå framåt och flytta SW9 | Ingen krasch, spelaren är kvar på samma ställe | OK |

## 4. Fel vi hittade

| Fel | Hur vi hittade det | Lösning |
|---|---|---|
| FPS visade alltid 0 | Skrev ut `timer_ticks` (var 0) och `mstatus` (bit 3 var 0) i konsolen | `csrsi` fungerar inte på DTEK-V. Bytte till `li` + `csrs` i `boot.S` |
