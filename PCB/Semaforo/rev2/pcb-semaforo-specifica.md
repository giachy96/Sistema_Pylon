# Scheda interna del semaforo: specifica v0.3 (2026-12-11), PCB_semaforo_rev2

Scheda PCB_semaforo_rev2: **192 x 250 mm**, 2 strati, quasi tutta THT. DRC KiCad 10 (DRC_sem8): **0 errori, 0 avvisi, 0 non connessi**. Derivata dai firmware in `Firmware AI/Pylon_Release_rev4_AI/PALO1/SEMAFORO` (v0.1 del 2026-12-10, qui aggiornata allo stato finale).

## Differenze rev1 -> rev2
- J20 (+12 V logica) ora è un morsetto REDCUBE M4 WP-THRBU 74650174, uguale a J21 (GND): un solo tipo di morsetto d'ingresso. Pista +12V_RAW rifatta verso Q20.
- Titolo in serigrafia aggiornato a rev2. Nessun altro cambiamento.
- DRC KiCad 10 eseguito sulla rev1 con J20 REDCUBE (DRC_sem8): 0/0/0. La rev2 differisce solo per il testo del titolo.

## Architettura
- 1 Mega 2560 (zoccolo shield UMEGA), 3 Nano (verde N2, rosso N3, blu N4), 4 moduli LoRa E220-900T22D su zoccolo (RF1-RF4), 1 nRF24L01+ PA+LNA (E01-ML01DP5, RF24, zoccolo 2x4).
- 6 canali lampada low-side (Q1-Q6, IRLU024N, TVP D1-D6 P6KE18A): 3 usati (rosso J1, verde J2, blu J3) + 3 di scorta (J4-J6). LED di stato LED1-LED6.
- Alimentazione: 12 V (J20, morsetto REDCUBE M4 come J21, stesso tipo per +12 V e GND; fusibile ATO 1 A solo logica F1) -> LM2596T-5.0 (U20) 5 V -> LD1117V33 (U21) 3,3 V per radio; ferrite FB1 e C140/C141 sul 3,3 V radio. Ritorno lampade e GND sul morsetto REDCUBE J21 (alta corrente). Q20 IRF4905 anti-inversione.
- Programmazione: USB-C (J40) -> CH340C (U42) -> multiplexer 4051 (U43-U45) con selettore rotativo SW40: posizioni 0-3 = Mega e 3 Nano.
- Diodi 1N5819 (D41-D44) isolano il 5 V di Mega e Nano dalla USB.

## Layout (rev1)
- Fila radio in alto, antenne verso l'alto, E220 allineati; nRF24 sul bordo come gli altri moduli RF.
- Gruppo USB (J40, U40, U42, mux, R/C) a destra del Mega, con apertura USB-C sul bordo destro.
- Serigrafia: logo, funzione di ogni Nano, legenda selettore SW40, etichette USB e RF24, titolo.
- 140 punti di test (pad nudi): non si monta nulla.

## Mappa pin (invariata da v0.1)
| Dispositivo | Segnale | Pin |
|---|---|---|
| Mega | E22 RX / TX | D10 / D11 |
| Mega | nRF24 CE / CSN | D7 / D8 |
| Mega | nRF24 SCK / MOSI / MISO | D52 / D51 / D50 |
| Mega | Lampada rosso / verde / blu | D4 / D5 / D6 |
| Mega | Link Nano VERDE / ROSSO / BLU | Serial1 (D18/D19) / Serial2 (D16/D17) / Serial3 (D14/D15) |
| Nano (x3) | E22 RX / TX | D2 / D3 |
| Nano (x3) | Link Mega (AltSoftSerial) RX / TX | D8 / D9 |
| Nano (x3) | Light | D12 |
Canali LoRa: Mega 10; Nano blu 25, rosso 15, verde 20.

## Da verificare prima dell'uso
- Corrente di ritorno lampade fino a circa 15 A di picco: fusibile esterno circa 25 A.
- Linee SPI a 5 V verso nRF24: valutare resistenze in serie 1k-5,1k (non montate).
- Marcatore pin 1 di RF24 in serigrafia: controllare la riga.
- FB1: ferrite assiale 600R@100MHz 1A, MPN non assegnato (in alternativa ponticello 0R).
- BOM senza codici LCSC per i pezzi THT (solo SMD: J40, U40, U42).
