# After the Final Whistle

Progetto Midterm di Computer Graphics – A.A. 2026/2027  
C++ / OpenGL 3.3 / Visual Studio 2022

## Descrizione

*After the Final Whistle* è un piccolo platform 2D ambientato in uno stadio di calcio di notte.

Il giocatore controlla un addetto allo stadio che deve raccogliere **7 palloni** rimasti dopo una partita. Per prenderli bisogna muoversi e saltare sulle piattaforme.

In alto, nel titolo della finestra, si vede quanti palloni sono stati raccolti. Quando si arriva a **7/7**, compare un messaggio di completamento. Si può ricominciare premendo **R**.

## Come avviare il gioco

1. Aprire `CG_Midterm_Workbench.sln` con **Visual Studio 2022**.
2. Selezionare **Debug | x64**.
3. Se Visual Studio segnala che manca GLM, usare **Ripristina pacchetti NuGet**.
4. Compilare con **Ctrl + Shift + B** e avviare con **Ctrl + F5**.

GLFW, GLAD e ImGui si trovano nella cartella `dependencies_GL_GLFW/`. GLM viene gestito tramite NuGet.

Per caricare correttamente shader e modelli, la cartella di lavoro deve essere quella del progetto. Questa impostazione è già presente nel file `.vcxproj`.

## Comandi

| Tasto | Azione |
|---|---|
| A / D oppure frecce sinistra/destra | Muovere il personaggio |
| SPACE | Saltare |
| R | Ricominciare |
| ESC | Uscire |

## Cosa ho realizzato

- Uno stadio notturno con campo, gradinate, sedili e riflettori.
- Un personaggio composto da 7 parti, che muove le gambe mentre cammina.
- 7 palloni e una bandiera modellati con curve cubiche di Hermite ed esportati in OBJ/MTL.
- Una bandiera che oscilla durante il gioco.
- Uno shader separato per lo sfondo, con un gradiente di colori notturni.
- Traslazioni, rotazioni e scale tramite Model Matrix.
- Geometrie riutilizzate in più istanze, come i palloni e i sedili.
- Raccolta dei palloni, contatore e messaggio finale.

Le animazioni e il movimento vengono aggiornati usando il delta time, in modo da non dipendere dalla velocità dei frame.

## File principali

| File | A cosa serve |
|---|---|
| `main.cpp` | Avvio del programma e ciclo principale |
| `Game.cpp`, `Game.h` | Personaggio, movimento, salto, collisioni e palloni |
| `Landscape.cpp`, `Landscape.h` | Stadio, riflettori e bandiera |
| `ShapeGenerator.*`, `DecorativeShapes.*` | Creazione delle forme geometriche |
| `Scene.*`, `Geometry.*`, `MeshData.h` | Gestione di geometrie e istanze |
| `Renderer.*`, `BackgroundRenderer.*`, `CoinRenderer.*` | Disegno degli oggetti e dello sfondo |
| `Shader.*`, `ShaderMaker.*` | Gestione degli shader |
| `PlayerShapeLoader.h` | Caricamento dei modelli OBJ/MTL |
| `shaders/` | File GLSL |
| `assets/` | Modelli del pallone e della bandiera |

## Codice di partenza

Come base ho usato *Mountain Quest*, il progetto fornito durante i laboratori di Computer Graphics. Ho mantenuto parte delle classi OpenGL e della logica già presente, come il movimento, il salto e le collisioni.

Ho poi adattato il gioco alla nuova ambientazione, aggiungendo il personaggio composto e animato, i modelli Hermite del pallone e della bandiera, l'animazione della bandiera e il contatore dei palloni.
