# Configuration 1 : Test Source USB vers Daisy (TDM)

Ce dossier contient la configuration pour tester le traitement audio où la source vient de l'USB (PC/Mac), passe par la Teensy, est envoyée à la Daisy en TDM pour traitement (effets hexaphoniques), puis revient.

## Contenu
- **TDM_DAISY/** : Firmware pour la Daisy (Esclave TDM, effectue le traitement DSP).
- **TeensyPass/** : Firmware pour la Teensy (Maître TDM, sert de pont USB-TDM).
- **GUI/** : Interface graphique Python (Contrôle MIDI).

## Branchements et Setup
(À compléter : schéma de branchement PCB, connexion USB, etc.)

## Configuration des Macros (C++)
Dans les fichiers sources, assurez-vous de configurer les macros pour cette configuration spécifique (ex: mode USB activé, mode Guitare désactivé).

### Sur Mac vs Windows
- **Mac** : (Insérer ici les instructions spécifiques au Mac, création périphérique MIDI, etc.)
- **Windows** : (Insérer ici les instructions pour Windows)
