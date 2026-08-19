# Configuration 2 : Test Guitare vers Daisy (TDM) avec GUI

Ce dossier contient la configuration pour utiliser une guitare comme source. Le signal passe par la PCB/Teensy, est envoyé à la Daisy via TDM pour le traitement DSP, et ressort par l'ampli via la PCB.

## Contenu
- **TDM_DAISY/** : Firmware pour la Daisy (Esclave TDM, DSP).
- **TeensyPass/** : Firmware pour la Teensy (Maître TDM, pont Analog-TDM).
- **GUI/** : Interface graphique Python.

## Branchements (PCB)
(À compléter : expliquer les branchements de la guitare sur la PCB, de la Teensy à la Daisy, et la sortie vers l'ampli).

## Configuration des Macros (C++)
Quelles macros activer/désactiver dans TDM_DAISY et TeensyPass pour lire l'entrée analogique plutôt que l'USB ?
(À compléter par l'utilisateur).

### Sur Mac vs Windows
- **Mac** : (Spécificités CoreAudio / MIDI Studio)
- **Windows** : (Spécificités Windows)
