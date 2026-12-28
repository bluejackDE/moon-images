# moon-images

Berechnete Detailbilder von Mondformationen im Streiflicht, für das private iPhone-Widget „Mondsüchtig“. Die Bilder sind **seitenverkehrt**, wie beim Blick durch ein Teleskop mit 90°-Zenitspiegel.

*Computed close-ups of lunar features under low sunlight, mirrored as seen through a telescope with a 90° star diagonal. Made for a private iPhone widget.*

**Inhalt:** 87 Formationen mit je 12 Sonnenständen, dazu 4 Bilder zum Lichteffekt „Mond-X“. Zusammen 1.048 Bilder, je 800 × 800 Pixel, JPEG in sRGB.

## Aufbau

Ein Ordner je Formation, zum Beispiel `theophilus/m035.jpg`:

- `m` zunehmender Mond (Morgenlicht, Sonne im Osten), `a` abnehmender Mond (Abendlicht)
- danach die Höhe der Sonne über der Formation in Zehntelgrad: `010`, `020`, `035`, `055`, `080`, `120`
- `mondx` enthält zusätzlich Bilder kurz vor und nach Sonnenaufgang, `m-005` steht für −0,5°

Mondnorden ist oben, Mondosten **links** (gespiegelt). Die Formation liegt in der Bildmitte. Das Bildfeld misst 500 km, bei großen Formationen bis 1.000 km.

## Berechnung

- Beleuchtung, Schlagschatten und Halbschatten aus Höhendaten berechnet, keine Fotos
- Schärfe auf rund 1,5 km begrenzt, etwa das Auflösungsvermögen eines Teleskops mit 150 mm Öffnung
- mittlere Libration, randnahe Formationen leicht zugewandt, daher Abweichungen nahe am Mondrand
- Belichtung je Bild angepasst, Helligkeiten sind nicht untereinander vergleichbar

Das Programm liegt in [`werkzeug/`](werkzeug). Die Bilder zeigen den ungefähren Anblick und eignen sich nicht für Messungen.

## Quellen und Nutzungsbedingungen

- Höhendaten: NASA/GSFC (LOLA, `LDEM_128`)
- Oberflächenhelligkeit: NASA/GSFC/Intuitive Machines (LROC, `WAC_EMP_643NM`)
- Namen und Koordinaten: IAU/USGS

Es gelten die Bedingungen dieser Quellen, siehe [LICENSE.md](LICENSE.md). bluejackDE erhebt keine eigenen Rechte an den Bildern.

Dies ist kein Angebot der genannten Einrichtungen und wird von ihnen nicht unterstützt.

---

Gepflegt von [bluejackDE](https://github.com/bluejackDE), erstellt mit Unterstützung von Claude (Anthropic).
