# Solaire-Tracker

Prototype de suiveur solaire avec un ESP32. Première étape : tester chaque
capteur de lumière séparément, puis les comparer pour choisir le meilleur.

## Capteurs

| Capteur | Ce qu'il donne | État |
|---|---|---|
| 4 photorésistances (LDR) nues + 10 kΩ | Une tension qui varie avec la lumière | Tests 1 et 4 |
| Module LDR bleu (VCC, GND, DO) | Seulement clair ou sombre | Tests 2 et 4 |
| DFRobot SEN0390, sous dôme | Une valeur de 0 à 200 000 lux, en I2C | Tests 3 et 4 |

## Câblage

Débrancher l'USB pendant le câblage. Les fils vifs sont à ajouter, les fils pâles sont déjà en place.

![Montage complet](docs/schemas/complet.svg)

**ESP32.** Le poser sur les rangées 1 à 19 de la breadboard, USB côté rangée 1,
la ligne de broches `3V3 … 5V` côté `f–j`. Il doit rester des trous libres en
colonne `j`. Toutes les broches utiles sont de ce côté. Se fier au nom imprimé
sur la carte, les numéros de rangée ci-dessous sont indicatifs.
Ne pas utiliser la broche voisine de `5V` comme GND : c'est normalement `CMD`.

**Alimentation**

![Alimentation](docs/schemas/1-alimentation.svg)

| De | Vers |
|---|---|
| 3V3 (rangée 19) | rail `+` du bas |
| GND, entre P12 et P13 (rangée 6) | rail `−` du bas |
| rail `+` du bas | rail `+` du haut |
| rail `−` du bas | rail `−` du haut |

**LDR.** Elles restent où elles sont. Une LDR n'a pas de sens de branchement.

![LDR](docs/schemas/2-ldr.svg)

| LDR | Pattes | Vers rail `+` | 10 kΩ vers rail `−` | Fil vers l'ESP32 |
|---|---|---|---|---|
| LDR1 | e28, e26 | rangée 28 | rangée 26 | rangée 26 → P34 |
| LDR2 | e22, e20 | rangée 22 | rangée 20 | rangée 20 → P35 |
| LDR3 | f28, f26 | rangée 28 | rangée 26 | rangée 26 → P32 |
| LDR4 | f22, f20 | rangée 22 | rangée 20 | rangée 20 → P33 |

LDR1 et LDR2 utilisent les trous `a–d`, LDR3 et LDR4 les trous `g–j` : les deux
moitiés de la breadboard ne sont pas reliées entre elles.

**Module bleu.** Le piquer dans la ligne j, composants tournés vers soi :

![Module bleu](docs/schemas/3-module.svg)

| Module | Rangée | Vers |
|---|---|---|
| DO | j25 | P27 |
| GND | j24 | rail `−` |
| VCC | j23 | rail `+` (**3V3, jamais 5V**) |

**SEN0390.** Se fier au nom ou au numéro des broches, pas à la couleur du câble
([documentation](https://wiki.dfrobot.com/sen0390/)) :

![SEN0390](docs/schemas/4-sen0390.svg)

| SEN0390 | Vers |
|---|---|
| 1 VCC | rail `+` (3V3) |
| 2 SCL | P26 |
| 3 SDA | P25 |
| 4 GND | rail `−` |
| 5 EN | P14 |

## Lancer un test

1. Dans l'IDE Arduino, installer « esp32 » d'Espressif Systems (gestionnaire de cartes).
2. Installer la bibliothèque **DFRobot_B_LUX_V30B** (gestionnaire de bibliothèques), pour les tests 3 et 4.
3. Choisir la carte **NodeMCU-32S** et le port USB.
4. Ouvrir le fichier `.ino` du test, téléverser, ouvrir le moniteur série à **115200 bauds**.

| Test | À faire | Résultat attendu |
|---|---|---|
| `tests/01_ldr_nue` | Couvrir chaque LDR avec le doigt, une par une | Seule sa tension baisse |
| `tests/02_module_ldr` | Tourner le potentiomètre, couvrir puis éclairer la LDR | `DO` change d'état. Noter quelle valeur correspond à « clair » |
| `tests/03_sen0390` | Approcher puis éloigner une lampe | La valeur en lux monte puis baisse |
| `tests/04_comparaison` | Suivre le protocole ci-dessous | Des lignes CSV |

## Protocole de comparaison

Avec `tests/04_comparaison`, taper le nom de chaque condition et ne plus bouger
pendant 4 secondes. Faire chaque condition 3 fois et copier les lignes dans
`resultats/mesures.csv`.

| Nom à taper | Condition |
|---|---|
| `noir` | Capteurs sous une boîte opaque |
| `ambiante` | Lumière de la pièce |
| `lampe_30cm` | Lampe à 30 cm, au-dessus |
| `lampe_10cm` | Lampe à 10 cm, au-dessus |
| `lampe_gauche` | Même lampe à 30 cm, inclinée à gauche |
| `lampe_droite` | Même lampe à 30 cm, inclinée à droite |
| `soleil` | Soleil direct |

Attention à l'ombre du module, plus haut que les LDR.

Ce qu'il faut comparer :

- **Sensibilité** : l'écart entre `ambiante`, `lampe_30cm` et `lampe_10cm`.
- **Stabilité** : `ecart_type`, le plus petit possible.
- **Ressemblance** : les 4 LDR doivent donner des valeurs proches dans la même lumière, sinon il faudra les étalonner.
- **Référence** : les tensions des LDR doivent suivre les lux du SEN0390.
- **Plein soleil** : la colonne `remarque` ne doit pas indiquer `SATURE`.

## Si la mesure indique SATURE

L'ADC de l'ESP32 mesure jusqu'à environ 3,1 V. Avec 10 kΩ, cette limite est
atteinte dès que la LDR descend sous environ 650 Ω, ce qui est probable au soleil.
Au-delà, les 4 LDR donnent la même valeur et le suiveur ne sait plus où viser.

Il faut alors une résistance fixe plus petite :

| Résistance fixe | Saturation quand la LDR passe sous |
|---|---|
| 10 kΩ | 645 Ω |
| 1 kΩ | 65 Ω |
| 220 Ω | 14 Ω |

Après un changement, modifier `R_FIXE_OHM` dans `04_comparaison.ino`.
