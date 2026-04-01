# ProjectBuilder v2.0

**Compilez et exécutez n'importe quel projet en un clic — sans mémoriser aucune commande.**

ProjectBuilder est un outil de bureau écrit en C++ qui analyse automatiquement un dossier de projet, détecte le langage et le framework utilisés, génère la commande de compilation appropriée, et permet d'exécuter le programme en un clic depuis une interface moderne.

---

## Fonctionnalités

- **Détection automatique** du langage et du framework (20+ types reconnus)
- **Compilation en un clic** — plus besoin de mémoriser `javac`, `g++`, `cargo build`, etc.
- **Exécution intelligente** — terminal pour les apps console, port pour les serveurs web
- **Recherche récursive** dans les sous-dossiers et détection des librairies
- **Interface moderne** — thème sombre style IDE 2026
- **Console intégrée** — affichage en temps réel des sorties de compilation
- **Stabilité** — correction du crash au second clic sur "Compiler"

---

## Langages et frameworks supportés

| Langage    | Types détectés                                             |
|------------|------------------------------------------------------------|
| C          | Simple (`gcc`)                                             |
| C++        | Simple (`g++`), Makefile, CMake                            |
| Java       | Simple (`javac`), Maven, Gradle, Spring Boot               |
| Python     | Simple, Django, Flask, FastAPI                             |
| Node.js    | Simple, Express, React (Vite/CRA), Vue.js, Angular, NestJS |
| TypeScript | Simple (`tsc`)                                             |
| C# / .NET  | Simple (`csc`), .NET SDK (`dotnet build`), ASP.NET Core    |
| Go         | Simple, Modules (`go build`)                               |
| Rust       | Cargo (`cargo build --release`)                            |
| PHP        | Simple, Laravel, Symfony                                   |
| Ruby       | Simple, Rails                                              |
| Kotlin     | Simple (`kotlinc`), Gradle                                 |

---

## Prérequis matériels

- Windows 10 / 11 (64 bits)
- Processeur : Intel Core i3 ou supérieur (testé sur Core i5 3ème génération)
- RAM : 4 Go minimum (12 Go recommandés)
- Carte graphique : Intel HD Graphics ou supérieur (OpenGL 3.3 requis)
- Stockage : ~50 Mo pour l'application

## Prérequis logiciels pour compiler ProjectBuilder

| Outil     | Requis pour              | Lien                                           |
|-----------|--------------------------|------------------------------------------------|
| MinGW-w64 | Compiler ProjectBuilder  | https://www.mingw-w64.org/                     |
| GLFW 3.4  | Inclus dans le projet    | déjà présent dans `glfw-3.4.bin.WIN64/`        |

## Prérequis pour les projets que vous ouvrirez

Installez uniquement ce dont vous avez besoin :

| Langage   | Outil à installer                        |
|-----------|------------------------------------------|
| Java      | JDK 17+ — https://adoptium.net          |
| Maven     | Apache Maven — https://maven.apache.org |
| Gradle    | Gradle — https://gradle.org             |
| Python    | Python 3.x — https://python.org         |
| Node.js   | Node.js LTS — https://nodejs.org        |
| C# / .NET | .NET SDK — https://dotnet.microsoft.com |
| Go        | Go — https://go.dev                     |
| Rust      | Rust (rustup) — https://rustup.rs       |
| PHP       | PHP — https://www.php.net               |
| Ruby      | Ruby — https://www.ruby-lang.org        |
| Kotlin    | Kotlin (via IntelliJ ou SDK)             |

---

## Structure du projet

```
ProjectBuilder/
├── src/
│   ├── main.cpp              Point d'entrée
│   ├── Application.h/cpp     Interface graphique (ImGui)
│   ├── ProjectAnalyzer.h/cpp Détection des langages et frameworks
│   ├── Compiler.h/cpp        Exécution des commandes de compilation
│   └── Logger.h/cpp          Gestion des logs console
├── imgui/                    Bibliothèque Dear ImGui + glad + backends
├── glfw-3.4.bin.WIN64/       Binaires GLFW pour Windows 64 bits
├── build/                    Dossier de sortie (généré à la compilation)
├── compile.bat               Script de compilation
└── README.md                 Ce fichier
```

---

## Compilation de ProjectBuilder

1. **Installer MinGW-w64** et ajouter son dossier `bin` au PATH Windows  
   *(exemple : `C:\mingw64\bin` ou le chemin de votre installation)*

2. Double-cliquer sur **`compile.bat`**

3. L'exécutable est généré dans `build\ProjectBuilder.exe`

> Le script utilise des chemins **relatifs** — vous pouvez déplacer le dossier du projet n'importe où.

---

## Utilisation

1. Lancer `build\ProjectBuilder.exe`
2. Cliquer sur **"Ouvrir un projet..."** dans la barre latérale
3. Sélectionner le dossier racine de votre projet
4. ProjectBuilder détecte automatiquement le type et affiche les informations
5. Cliquer sur **"Compiler"** — la progression apparaît dans la console en bas
6. Une fois compilé, cliquer sur **"Exécuter"** — un terminal s'ouvre avec le programme

---

## Correction de bugs v2.0

### Bug corrigé : crash au second clic sur "Compiler"
**Cause** : le flag `m_compiling` n'était pas correctement réinitialisé si le thread se terminait de façon inattendue, et l'objet `Compiler` gardait un état invalide après le premier appel.



## Architecture technique

- **Interface** : Dear ImGui 1.91 + GLFW 3.4 + OpenGL 3.3 (via glad)
- **Langage** : C++17
- **Threading** : `std::thread` + `std::atomic` pour la compilation en arrière-plan
- **Compilation** : `_popen` pour capturer la sortie des commandes en temps réel
- **Système de fichiers** : `std::filesystem` pour la recherche récursive

---

## FAQ

**Q : Le projet Python ne compile pas.**  
R : Python est un langage interprété. Cliquez sur "Compiler" pour installer les dépendances (`pip install -r requirements.txt`), puis "Exécuter".

**Q : Mon projet React affiche "Pret à exécuter" sans avoir cliqué Compiler.**  
R : Si `node_modules/` existe déjà, le projet est prêt. Compilez pour mettre à jour les dépendances via `npm install`.

**Q : L'exécutable ne se lance pas.**  
R : Vérifiez que `glfw3.dll` est dans le dossier `build/`. Le script `compile.bat` le copie automatiquement.

**Q : Puis-je utiliser Yarn ou pnpm à la place de npm ?**  
R : Oui, ProjectBuilder détecte automatiquement `yarn.lock` et `pnpm-lock.yaml` et utilise le bon gestionnaire.
