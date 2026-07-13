# Dépôt des Projets et Bancs de Test - Stage Paul Mathéo

Bienvenue sur ce dépôt centralisé. À terme, ce dépôt GitHub aura pour vocation de regrouper **l'ensemble des travaux finaux et bancs de test** développés au cours du stage.

Chaque projet ou banc de test majeur dispose (ou disposera) de son propre dossier dédié à la racine.

---

## 📂 Architecture du Dépôt

### 1. `GUI TEST USB` (Banc de Test Hexaphonique)
Ce dossier contient actuellement le projet complet du **Banc de Test Hexaphonique**.
- **`GUI TEST USB/GUI/`** : Interface graphique développée en Python.
- **`GUI TEST USB/TeensyPass/` & `GUI TEST USB/TDM_DAISY/`** : Code embarqué en C++ conçu pour être exécuté sur un microcontrôleur (Teensy 4.1).
- **Fichiers Audio (`.wav`)** : Les fichiers audio lourds (comme `Hexa.wav`) gérés via **Git LFS**.
- **`TeensyxDaisy.rpp`** : Le projet audio REAPER associé au banc de test.

### 2. Autres Projets (À venir)
*D'autres dossiers contenant de nouveaux bancs de test seront ajoutés ultérieurement à la racine de ce dépôt.*

---

## 🎵 Accès aux fichiers audio lourds (Git LFS)

Pour l'ensemble du dépôt, les fichiers audio lourds (les `.wav` de plus de 100 Mo) sont gérés de manière transparente avec **Git LFS** (Large File Storage). Plus besoin de liens Google Drive externes !
Pour récupérer l'intégralité des projets, y compris les fichiers audio :
1. Assurez-vous d'avoir installé [Git LFS](https://git-lfs.com/) sur votre machine (`git lfs install`).
2. Clonez simplement le dépôt : `git clone <url-du-repo>`
Les fichiers `.wav` seront téléchargés automatiquement dans leur taille d'origine.

---

## 🛠️ Instructions Spécifiques : `GUI TEST USB`

Si vous souhaitez travailler sur le projet **Banc de Test Hexaphonique** (dossier `GUI TEST USB`), voici les instructions de configuration :

### Installation de l'Interface Graphique (Python)
L'interface graphique nécessite la bibliothèque `customtkinter`.
1. **Ouvrez un terminal** dans le dossier `GUI TEST USB/GUI/`.
2. **Créez un environnement virtuel** :
   ```bash
   python -m venv venv
   ```
3. **Activez l'environnement virtuel** :
   - Sur Windows : `venv\Scripts\activate`
   - Sur macOS/Linux : `source venv/bin/activate`
4. **Installez les dépendances** :
   ```bash
   pip install customtkinter
   ```
5. **Lancez l'interface** :
   ```bash
   python main.py
   ```

### Compilation et Flash du Code Embarqué (C++)
Le code pour la Teensy 4.1 est géré avec **PlatformIO** intégré à Visual Studio Code.
1. **Installez Visual Studio Code** et ajoutez l'extension **PlatformIO IDE**.
2. **Ouvrez le dossier** `GUI TEST USB/TeensyPass` ou `GUI TEST USB/TDM_DAISY` directement dans VS Code.
3. PlatformIO va automatiquement détecter le fichier `platformio.ini` et configurer l'environnement.
4. **Branchez votre Teensy 4.1** en USB.
5. Cliquez sur le bouton **Upload** (la flèche vers la droite) en bas de la fenêtre VS Code pour flasher la carte.

---
*Ce projet est maintenu dans le cadre du stage de Paul Mathéo chez Impulsia.*
