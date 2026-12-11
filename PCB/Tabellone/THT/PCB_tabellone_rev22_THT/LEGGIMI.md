# Archivio Pylon rev22 (2026-12-11)

Due schede, entrambe con DRC KiCad 10 a 0 errori, 0 avvisi, 0 non connessi.

| Cartella | Contenuto |
|---|---|
| tabellone_rev22/ | PCB_tabellone_rev22.kicad_pcb, gerber + drill, layout.pdf, DRC_KiCad10.rpt |
| semaforo_rev1/ | PCB_semaforo_rev1.kicad_pcb, gerber + drill, layout.pdf, DRC_KiCad10.rpt |
| BOM/ | BOM_*.csv (con produttore, MPN, stato MPN), BOM_complete_rev22.xlsx (acquisti totali), BOM_JLCPCB_*.csv (solo SMD, con LCSC) |
| CPL/ | CPL_*_completa.csv (tutti i componenti, con tipo THT/SMD/pad) e CPL_JLCPCB_*_SMD.csv (solo SMD per l'assemblaggio) |
| docs/ | specifiche aggiornate di semaforo e tabellone |

## Note su BOM e CPL
- Coordinate CPL in mm nello stesso riferimento dei gerber (origine assoluta, Y negativa), come da export KiCad.
- Assemblaggio JLC solo per i pezzi SMD: tabellone U30, U40, U41, U42, U46, J40; semaforo U40, U42, J40. Tutto il resto è THT a mano. BT20 e SW40 (tabellone, semaforo SW40) a mano.
- Rotazione JLC: verificare l'anteprima di JLCPCB su J40, U30, U41 (alcuni package richiedono correzione).
- Stato MPN: "Verificato" = codice controllato; "Probabile" = codice plausibile da confermare sul sito del distributore; "Generico"/"Da assegnare" = scelta da fare (FB1 del semaforo non ha MPN).
- Il codice LCSC di USBLC6-2SC6 (C7519) va confermato in fase di ordine.
- 1N5822/1N5819/SB330 sono gli equivalenti THT dei diodi chiamati SS34/SS14 nelle etichette dei valori.
- Punti di test (TP): pad nudi, nessun componente. Fori H: viti/distanziali M3.
