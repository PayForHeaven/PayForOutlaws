<div align="center">

<img src="assets/PayForOutlaws.png" alt="Pay For Outlaws" width="160">

# Pay For Outlaws

**Votre Ouest. Vos règles. · Your West. Your Rules.**

Gestionnaire de sessions privées pour Red Dead Online / Private session manager for Red Dead Online

[![Téléchargement / Download](https://img.shields.io/badge/Download-Windows%20x64-a92430?style=for-the-badge)](https://github.com/PayForHeaven/PayForOutlaws/releases/latest)
[![GitHub](https://img.shields.io/badge/GitHub-PayForHeaven-181717?style=for-the-badge)](https://github.com/PayForHeaven)
[![Discord](https://img.shields.io/badge/Discord-Black%20Dragons-5865F2?style=for-the-badge)](https://discord.gg/x6KA6B2geB)

[Français](#français) · [English](#english)

<img src="assets/frontier-background.png" alt="Pay For Outlaws — western landscape" width="850">

</div>

## Français

**Pay For Outlaws** est un launcher Windows indépendant, développé pour simplifier la configuration de sessions privées entre amis dans Red Dead Online à l'aide d'un fichier `startup.meta`.

### Fonctionnalités

- Installation et restauration du mode d'origine depuis une interface graphique western.
- Détection du dossier de Red Dead Redemption 2 (Steam, Epic Games et Rockstar), avec sélection manuelle.
- Codes de session personnalisés, génération automatique et copie.
- Jusqu'à 12 profils favoris enregistrés localement.
- Sauvegarde des fichiers inconnus et protection contre les modifications pendant que le jeu est lancé.
- Lancement du jeu depuis le launcher, lorsque la configuration le permet.
- Interface disponible en français et anglais.
- Espace Discord Black Dragons avec widget officiel.
- Installateur et mode portable Windows x64.

### Installation

1. Ouvrir les [Releases GitHub](https://github.com/PayForHeaven/PayForOutlaws/releases/latest).
2. Télécharger l'archive Windows dans **Assets**, puis l'extraire.
3. Exécuter `PayForOutlaws-Setup.exe` et suivre l'installation.
4. Ouvrir Pay For Outlaws, accepter la demande UAC de Windows et vérifier le dossier du jeu.
5. Fermer RDR2 avant d'installer ou de retirer le mode privé. Partager le même code de session avec les amis concernés, puis relancer le jeu.

Pour le mode portable, garder `PayForOutlaws.exe`, `PayForOutlaws-Widget.exe` et `WebView2Loader.dll` dans le même dossier. L'intégration Discord nécessite le Runtime Microsoft Edge WebView2 Evergreen ; le bouton d'ouverture dans le navigateur reste disponible.

### Important

- Modificateur non officiel, sans affiliation avec Rockstar Games. Certaines activités peuvent être indisponibles et aucun risque de sanction ne peut être exclu.
- Les exécutables ne sont pas signés Authenticode ; Windows peut afficher un avertissement. Téléchargez uniquement depuis la Release de ce dépôt et vérifiez les sommes de contrôle.
- Ces versions ont été vérifiées par des tests automatisés hors ligne ; les usages réels de RDO et les environnements Windows peuvent varier.
- Ne publiez pas votre code de session. Le modèle public ne contient pas le code privé d'origine.

## English

**Pay For Outlaws** is an independent Windows launcher that helps friends configure private Red Dead Online sessions through a `startup.meta` file.

### Features

- Install private-session mode and restore the original mode from a western-themed graphical interface.
- Detect the Red Dead Redemption 2 installation (Steam, Epic Games and Rockstar), or select it manually.
- Create, generate and copy custom session codes.
- Save up to 12 local profiles.
- Back up unrecognized files and prevent changes while the game is running.
- Launch the game from the launcher when supported by the configuration.
- French and English interface.
- Black Dragons Discord section with the official widget.
- Windows x64 installer and portable mode.

### Installation

1. Open the [latest GitHub release](https://github.com/PayForHeaven/PayForOutlaws/releases/latest).
2. Download the Windows archive under **Assets**, then extract it.
3. Run `PayForOutlaws-Setup.exe` and follow the installer.
4. Open Pay For Outlaws, approve Windows UAC and check your game folder.
5. Close RDR2 before installing or removing private-session mode. Share the same session code with the intended friends, then restart the game.

Portable mode requires `PayForOutlaws.exe`, `PayForOutlaws-Widget.exe` and `WebView2Loader.dll` in the same folder. The embedded Discord widget requires the Microsoft Edge WebView2 Evergreen Runtime; an external browser option is available.

### Important

- Unofficial modification, not affiliated with Rockstar Games. Some activities may be unavailable, and sanctions cannot be ruled out.
- Binaries are not Authenticode-signed; Windows may display a warning. Download only from this repository's release and verify the checksums.
- Automated offline tests do not guarantee real-world RDO or Windows compatibility.
- Do not publish your private session code. The public template does not contain the original private code.

## Build / Compilation

Native Win32 C · Windows x64 target · Linux x86-64 or WSL build host.

Requires GCC, GNU binutils and Python 3.

```bash
python3 tools/build.py --out ./release
bash tests/run.sh
python3 tests/verify_pe.py ./release
```

See [technical documentation / documentation technique](docs/BUILD.md) and [test results / résultats des tests](tests/results.txt).

## License / Licence

Original code: [MIT](LICENSE). The supplied `startup.template` and Black Dragons visual assets are not automatically covered by this license. Microsoft WebView2 Loader retains its [own license](third_party/webview2/LICENSE.txt). Red Dead Redemption 2 and Red Dead Online belong to their respective rights holders.

**Developed by [PayForHeaven](https://github.com/PayForHeaven) · Owned by Black Dragons.**

[Join the community / Rejoindre la communauté](https://discord.gg/x6KA6B2geB)
