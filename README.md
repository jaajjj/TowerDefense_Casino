<h1 align="center">🎰 Gamble TD</h1>

<p align="center">
  <img src="docs/media/tower_menu.png" width="700" alt="Menu principal de Gamble TD" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Unreal_Engine_5-0E1128?style=for-the-badge&logo=unrealengine&logoColor=white" alt="Unreal Engine 5" />
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Data_Assets-D4AF37?style=for-the-badge" alt="Data Assets" />
  <img src="https://img.shields.io/badge/itch.io-Bientôt-FA5C5C?style=for-the-badge&logo=itchdotio&logoColor=white" alt="itch.io" />
</p>

<p align="center">
  <em>Un tower defense où chaque tour est une machine de casino. Faites vos jeux… et priez pour le jackpot.</em>
</p>

---

## Contexte du Projet

**Gamble TD** est un tower defense réalisé sous **Unreal Engine 5** en **C++** à l'**UQAC** (2026).

🎯 **Objectif du projet :** créer un tower defense complet dont tout l'équilibrage (tours, ennemis, vagues) est piloté par des **Data Assets** et une **Data Table**, sans toucher au code.

✨ **Point perso :** tout le jeu est dans l'univers du **casino**, et les tours reposent sur des **mécaniques de gambling**. Chaque tir est un pari !

---

## Le Concept

Des hordes de champignons et de crapauds marchent vers votre casino. Placez vos tours le long du chemin, dépensez vos **jetons** pour les améliorer et protégez les **PV du casino** jusqu'à la dernière vague.

Mais ici, rien n'est garanti : vos tours **tirent au sort** leurs dégâts. 🎲

---

## Les Tours

| Tour | Mécanique de gambling | Effet |
|:---:|---|---|
| 🎰 **Machine à sous** | À chaque tir, les rouleaux tournent. **Rien**, **Paire** ou **Triplet** ? | Dégâts ×1, ×2 ou **×4 (Jackpot)**, avec un projectile différent selon le résultat. Les chances de Paire et de Triplet augmentent avec le niveau. |
| 🎡 **Roulette** | Le joueur **parie sur Rouge ou Noir**, puis la roue tourne. | Pari gagné : ×1,5. Pari perdu : ×0,5. **Vert** : ×5 sur toute la zone ! |
| 🍬 **Distributeur de chewing-gum** | La tour fiable, sans hasard. | Tire des boules de chewing-gum en continu sur la cible la plus proche. |

---

## Fonctionnalités Principales

- 🎲 **Tours à hasard** : machine à sous et roulette, avec des probabilités qui évoluent à chaque amélioration.
- 🪙 **Économie de jetons** : gagnez des jetons en éliminant des ennemis, puis achetez, améliorez (jusqu'au niveau 5) ou revendez vos tours.
- 🏗️ **Placement libre** : aperçu vert ou rouge selon que l'emplacement est valide, avec affichage de la portée.
- 🌊 **Vagues scriptées** : chaque vague définit quels ennemis apparaissent, par quel portail et à quel rythme.
- 🍄 **4 types d'ennemis** : petit, moyen, gros et rare, chacun avec ses PV, sa vitesse, ses dégâts et sa récompense.
- 🎵 **Ambiance casino** : sons de jetons, de début et de fin de vague, et une musique qui ralentit à la défaite.

---

## Aperçu

<p align="center">
  <img src="docs/media/tower_2_vague.gif" width="700" alt="Une vague en cours" />
  <br>
  <i>Une vague de MiniBoss face aux machines à sous, roulettes et distributeurs</i>
</p>

<p align="center">
  <img src="docs/media/tower_1_placement.gif" width="420" alt="Placement d'une tour" />
  <img src="docs/media/tower_3_roulette.gif" width="420" alt="Tour Roulette" />
  <br>
  <i>Placement d'une tour avec sa portée · Menu et attaque de la tour Roulette</i>
</p>

---

## Côté Technique : les Data Assets

Tout l'équilibrage du jeu passe par des assets de données, modifiables dans l'éditeur :

```
UTowerDataAsset              → coût, dégâts, portée, cadence, bonus par niveau, sons
 ├── USlotTowerDataAsset     → % de Paire / Triplet, multiplicateurs, projectiles
 ├── URouletteTowerDataAsset → % de Vert, rayon de la zone
 └── UGumballTowerDataAsset  → projectile chewing-gum
UEnemyDataAsset              → PV, vitesse, dégâts au casino, récompense en jetons
DT_Wave (FWaveConfig)        → séquence de spawn, portail, délais, entracte
```

- **`ATowerBase`** : classe abstraite qui gère le ciblage, le cooldown, les niveaux et le mode aperçu. Chaque tour redéfinit seulement `ExecuterAttaque()`.
- **`AWaveManager`** : lit la Data Table et enchaîne les vagues et les entractes, puis prévient le HUD par des delegates.
- **`AGameMode_TD`** : gère les jetons, les PV du casino, la victoire et la défaite.

---

## Stack Technique

- **Moteur :** Unreal Engine 5
- **Langage :** C++ & Blueprints (UMG pour l'interface)
- **Données :** Primary Data Assets & Data Tables
- **Effets :** Niagara
- **Versioning :** Git + Git LFS

---

## Jouer

🎮 Lien itch.io : *bientôt disponible*
