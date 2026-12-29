# Pay For Outlaws
**Your West. Your Rules.**  
Version 1.4.1 · PayForHeaven / Black Dragons

Gestionnaire de sessions privées Red Dead Online (Windows x64), basé
sur le modèle `startup.meta` fourni par Black Dragons.

## Fonctionnalités

- Interface Win32 immersive avec Accueil/Jouer, Session, Profils, Réglages et Discord.
- Menu déroulant FR/EN avec drapeaux dessinés et préférence mémorisée.
- Accueil : titre Sessions privées / Private sessions, slogan localisé et crédits actualisés.
- Monogramme Black Dragons argenté dans la barre latérale du launcher et de l’installateur. Icône Windows inchangée.
- Rubrique Discord : invitation fixe `https://discord.gg/x6KA6B2geB`, copie du lien et **widget officiel Discord 350 × 500, thème dark** (aucune reconstruction des salons ou membres).
- Widget hébergé par un compagnon WebView2 séparé, exécuté avec le jeton standard de l’utilisateur, et aligné dans la zone droite du launcher dans une fenêtre possédée (sans reparentage Chromium). Aucun objet hôte ni message web vers les opérations administrateur.
- Le pseudo PayForHeaven reste visible sur tous les onglets et ouvre `https://github.com/PayForHeaven` dans le navigateur standard.
- Installateur adaptatif : installation ou mise à jour, détection du launcher ouvert, état/erreurs intégrés, bouton d’ouverture explicite une fois terminé. Les profils et fichiers du jeu sont conservés.
- Illustration western plein écran et fenêtre sans barre de titre classique.
- Rendu GDI+ anti-crénelé, réutilisation du fond réel sous les contrôles,
  navigation sans contour de focus parasite (focus clavier maintenu).
- Installation portable ou installateur par utilisateur.
- Détection et sélection manuelle de RDR2 : Steam, Epic, Rockstar.
- Codes de session alphanumériques, génération cryptographique et copie.
- Écriture atomique du modèle, avec sauvegarde des fichiers inconnus.
- Retour au mode d'origine, contrôle de jeu en cours d'exécution.
- Traitement de la lecture seule. Manifeste Windows requireAdministrator pour le launcher.
- Le jeu est démarré, si possible, à partir du jeton non élevé du bureau interactif ; aucun démarrage élevé forcé.
- Jusqu'à douze profils locaux, lancement de RDR2 et icône de marque.

## Sources

- `app.c` : programme, installateur et logique de session.
- `widget_host.c` : hôte WebView2 standard, charge directement l’URL officielle du widget, avec état de chargement et code d’erreur.
- `discord_dock.h` : lancement du compagnon via jeton standard et association de sa fenêtre possédée par PID et synchronisation de sa position/visibilité.
- `third_party/webview2/` : WebView2Loader.dll x64 officiel (Microsoft.Web.WebView2 1.0.2903.40, licence incluse).
- `win.h` / `imports.json` : interfaces Win32 et imports système.
- `assets/startup.template` : contenu fourni, sans code de session.
- `assets/PayForOutlaws.ico` : icône Windows 16–256 px.
- `assets/PayForOutlaws.png` : emblème western validé.
- `assets/sidebar-dragon.ico` : monogramme fourni, réservé à la barre latérale du launcher.
- `assets/frontier-background.png` : illustration western générée pour le projet.
- `assets/frontier-background.bgr` : fond BGR 1032 × 672 prêt à afficher.
- `tools/build.py` : compilation et empaquetage PE x64.
- `tests/core_test.c` : tests de la logique de session avec API simulées.
- `tests/widget_host_test.c` : tests de la navigation autorisée, popups, permissions et succès/échec du widget.
- `tests/widget_dock_test.c` : tests de la position et de la visibilité de la fenêtre possédée.

## Compilation reproductible

Le programme est en C natif Win32. Le build requiert Linux x86-64
(ou WSL) avec GCC, GNU binutils et Python 3. Aucun SDK Windows,
runtime .NET ni module Python tiers n'est requis.

```bash
python3 tools/build.py --out ./release
```

Le script compile le code avec l'ABI Microsoft x64 et assemble les
images PE32+ avec les imports, l'icône multi-résolutions, les
métadonnées de version et le manifeste Windows. L'installeur embarque
exactement le binaire portable produit par ce même build.

### Tests

```bash
bash tests/run.sh
python3 tests/verify_pe.py ./release
```

Les tests appellent les fonctions de session de production avec des
simulations du système de fichiers et des API Windows. Ils vérifient
la création du dossier data, la conservation de la structure originale,
la reconnaissance du code, le remplacement privé, la restauration à
l'identique et les protections en cas d'erreurs. Ils contrôlent aussi
le refus d'utiliser un jeton élevé pour lancer le jeu. Le vérificateur
PE lit les manifestes réellement embarqués par les deux exécutables.
Les tests du widget valident les règles de navigation et de permissions
avec des objets COM simulés. Le vérificateur PE valide le manifeste non élevé
du compagnon, la présence de l’URL officielle et du lien GitHub ; les deux groupes d’icônes sont vérifiés dans chaque exécutable.
Le widget Discord doit être activé sur le serveur et joignable depuis le PC. En cas d’échec, la vue affiche un code de diagnostic au lieu d’un panneau noir.
Pour l’affichage intégré, le Runtime Microsoft Edge WebView2 Evergreen
doit être installé (déjà présent sur la plupart des Windows 10/11).
Le chargeur officiel est inclus ; si le Runtime manque ou que le docking
échoue, le bouton d’ouverture du widget officiel dans le navigateur reste disponible.

Pour le mode portable, garder PayForOutlaws.exe, PayForOutlaws-Widget.exe et
WebView2Loader.dll dans le même dossier. L’installateur est autonome et
intègre tous ces fichiers ainsi que la licence du chargeur.

**Limites de validation :** ces tests ne remplacent pas un test réel
du chargeur Windows, de l'interface graphique, des raccourcis, de l’intégration graphique WebView2, de la
détection des boutiques et de l'accès à une session RDO. Les binaires
ne sont pas signés Authenticode.

Lancez les premiers tests sur une copie de dossier de jeu ou une
installation de test, puis testez sur RDR2 fermé. Avant distribution
publique, validez à deux joueurs, avec le même code, puis avec deux
codes différents. Enfin, testez la restauration du mode d'origine.

## Licence

Le code original du projet est proposé sous licence MIT (voir
`LICENSE`). Le modèle de fichier et l'emblème fournis ne sont pas
couverts automatiquement par cette licence. Aucun lien officiel
avec Rockstar Games.

## Droits administrateur

Le launcher embarque le manifeste `requireAdministrator`. Windows
demande normalement l'accord UAC à l'ouverture ; il ne s'agit pas d'un
contournement de ce mécanisme. L'installeur conserve `asInvoker` pour
rester installé dans le profil Windows courant. Le lancement du jeu
tente d'utiliser le jeton standard de l'utilisateur du bureau ; si
Windows refuse, il faut ouvrir RDR2 depuis sa plateforme habituelle.
