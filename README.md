# Banc de Test Hexaphonique

Bienvenue sur le dépôt du projet de **Banc de Test Hexaphonique**. Ce projet combine une interface graphique en Python, du code embarqué en C++ pour microcontrôleur, ainsi que des ressources audio et un projet REAPER.

## Structure du Projet

Le dépôt est organisé de la manière suivante :

- **`GUI/`** : Contient l'interface graphique développée en Python.
- **`TeensyPass/` & `TDM_DAISY/`** : Contiennent le code embarqué en C++ conçu pour être exécuté sur un microcontrôleur (Teensy 4.1).
- **Fichiers Audio (`.wav`)** : Les fichiers audio lourds (comme `Hexa.wav`) sont désormais directement inclus dans le dépôt grâce à **Git LFS** (Large File Storage). Plus besoin de liens Google Drive externes !
- **`TeensyxDaisy.rpp`** : Le projet audio REAPER associé au banc de test.

## Accès aux fichiers audio lourds (Git LFS)

Contrairement aux versions précédentes, les fichiers audio lourds (les `.wav` de plus de 100 Mo) sont gérés de manière transparente avec **Git LFS**. 
Pour récupérer l'intégralité du projet, y compris les fichiers audio :
1. Assurez-vous d'avoir installé [Git LFS](https://git-lfs.com/) sur votre machine (`git lfs install`).
2. Clonez simplement le dépôt : `git clone <url-du-repo>`
Les fichiers `.wav` seront téléchargés automatiquement dans leur taille d'origine.

## Installation et Utilisation de l'Interface Graphique (GUI)

L'interface graphique est développée en Python et nécessite la bibliothèque `customtkinter`.

1. **Ouvrez un terminal** dans le dossier `GUI/`.
2. **Créez un environnement virtuel** (recommandé pour isoler les dépendances) :
   ```bash
   python -m venv venv
   ```
3. **Activez l'environnement virtuel** :
   - Sur Windows : `venv\Scripts\activate`
   - Sur macOS/Linux : `source venv/bin/activate`
4. **Installez les dépendances** :
   ```bash
   pip install customtkinter
   # Ajoutez d'autres dépendances si nécessaire (ex: pyserial)
   ```
5. **Lancez l'interface** :
   ```bash
   python main.py
   ```
   *(Remplacez `main.py` par le nom de votre script principal si différent).*

## Compilation et Flash du Code Embarqué (C++)

Le code pour la Teensy 4.1 est géré avec **PlatformIO** intégré à Visual Studio Code.

1. **Installez Visual Studio Code** et ajoutez l'extension **PlatformIO IDE**.
2. **Ouvrez le dossier** `TeensyPass` ou `TDM_DAISY` directement dans VS Code.
3. PlatformIO va automatiquement détecter le fichier `platformio.ini` et configurer l'environnement.
4. **Branchez votre Teensy 4.1** en USB.
5. Utilisez le bouton **Upload** (la flèche vers la droite) en bas de la fenêtre VS Code (dans la barre d'outils PlatformIO) pour compiler et flasher le code sur la carte.

---
*Ce projet est maintenu dans le cadre du stage de Paul Mathéo chez Impulsia.*
