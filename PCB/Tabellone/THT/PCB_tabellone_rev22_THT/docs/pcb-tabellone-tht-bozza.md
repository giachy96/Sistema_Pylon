# Scheda tabellone tutta THT (rev22, da rev21)

Stato (2026-12-11): **PCB_tabellone_rev22 pronto. DRC KiCad 10: 0 errori, 0 avvisi, 0 non connessi** (rapporto DRC_r22c). Scheda 341 x 350 mm. La rev21 resta intatta come riferimento (aveva 110 sovrapposizioni courtyard, 95 differenze libreria e altri avvisi).

## Cosa è cambiato da rev21 a rev22
- Eliminate tutte le sovrapposizioni dei courtyard (componenti separati, R4C e R7C spostate).
- Rirouting delle reti toccate (R4_M0, R5_AUX, L1_T2N_M, N6_RXD0, N8_TXD0, N6_RST, RP_G, LED1-A) e riconnessione delle isole GND; rimossi due via GND in conflitto di foro.
- Avvisi libreria: le 95 resistenze R_Axial_DIN0204 non puntano più alla libreria Resistor_THT (stessa soluzione del semaforo).
- Testi serigrafia UTEENSY a 0,8 mm, testo UMEGA specchiato sul lato B.
- Nessuna modifica di rete o di componenti: stessa BOM della rev21.

## Esito SMD / THT
Su 293 componenti SMD originali, 287 sono THT. Restano SMD: U30 (SOIC-20), U40 e U46 (USBLC6-2SC6), U41 (CH334R), U42 (CH340C), J40 (USB-C): montati da JLC. BT20 e SW40 si saldano a mano.

## Decisioni dell'utente
1. U30 (5 V -> 3,3 V) resta SMD. 2. J40 USB-C resta SMD, R40/R41 THT. 3. D48 SB330 (DO-201AD). 4. U41 CH334R montato da JLC. 5. Resistenze orizzontali 1/8 W passo 5,08 (MFR-12FRF52); 72 ponticelli 0R verticali DIN0207 P2.54 (R201-R248, R301-R324).

## Da verificare
- U20: sfalsamento piedini TO-220-5. L20: 33 uH Isat >= 3 A (Fastron 09HCP-330M-50). F6: Bourns MF-RHT050 (suffisso). C20: 2200 uF/25 V D12.5 non standard (D16), controllare ingombro. D41-D47: 1N5819 valido se il Nano assorbe meno di 1 A. C26: ESR per LD1117. MPN "Probabile" e "Generico" della BOM da confermare prima dell'ordine.

## Passi successivi
1. Controllare PDF di layout e serigrafia. 2. Ordine JLC: PCB + assemblaggio dei 6 pezzi SMD (BOM_JLCPCB + CPL_JLCPCB_SMD), il resto a mano.
