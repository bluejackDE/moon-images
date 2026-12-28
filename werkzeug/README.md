# Werkzeug

Rechnet die Mondbilder neu. Benötigt gcc mit OpenMP und Python mit numpy, opencv und Pillow.

1. Rohdaten in diesen Ordner laden, zusammen rund 3,2 GB:
   - `ldem_128.img` von der [LOLA-Datenablage im PDS](https://pds-geosciences.wustl.edu/lro/lro-l-lola-3-rdr-v1/lrolol_1xxx/data/lola_gdr/cylindrical/img/), speichern als `full.img`
   - vom [LROC-Archiv WAC_EMP](https://data.lroc.im-ldi.com/lroc/view_rdr/WAC_EMP) (PDS-Download, 643 nm):

     | Kachel | speichern als |
     |---|---|
     | `E300N0450_064P` | `N.img` |
     | `E300S0450_064P` | `S.img` |
     | `E300N3150_064P` | `E300N3150_064P.img` |
     | `E300S3150_064P` | `E300S3150_064P.img` |
     | `P900N0000_152P` | `PN.img` |
     | `P900S0000_152P` | `PS.img` |

2. `gcc -O3 -march=native -ffast-math -fopenmp relief2.c -o relief2 -lm`
3. `python3 alle.py ausgabe` rechnet alles, `python3 alle.py ausgabe theophilus` nur eine Formation.
