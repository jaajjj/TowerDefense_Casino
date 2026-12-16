<div align="center">

<img src="docs/media/tower_menu.png" width="100%" alt="Écran titre de Gamble TD" />

# Gamble TD

**Un tower defense où chaque tour est une machine de casino. Chaque tir est un pari.**

<img src="https://img.shields.io/badge/Unreal_Engine-5.8-B8860B?style=flat-square&logo=unrealengine&logoColor=white" alt="Unreal Engine 5.8" />
<img src="https://img.shields.io/badge/C++-B8860B?style=flat-square&logo=cplusplus&logoColor=white" alt="C++" />
<img src="https://img.shields.io/badge/Data_Assets-B8860B?style=flat-square" alt="Data Assets" />
<img src="https://img.shields.io/badge/UQAC-2026-C2185B?style=flat-square" alt="UQAC 2026" />

[Le projet](#le-projet) &nbsp;·&nbsp; [Les tours](#les-tours) &nbsp;·&nbsp; [Aperçu](#aperçu) &nbsp;·&nbsp; [Sous le capot](#sous-le-capot) &nbsp;·&nbsp; [Jouer](#jouer)

</div>

<br>

## Le projet

<table>
<tr>
<td width="50%" valign="top">

**Objectif**

Créer un tower defense complet dont tout l'équilibrage passe par des Data Assets et une Data Table : tours, ennemis et vagues se règlent dans l'éditeur, sans toucher au code.

</td>
<td width="50%" valign="top">

**Ma touche**

Le thème du casino, jusque dans les mécaniques. Les tours sont des machines à sous et des roulettes, et leurs dégâts dépendent du hasard. On ne sait jamais si le prochain tir sera un jackpot.

</td>
</tr>
</table>

Des vagues de champignons et de crapauds avancent vers le casino. On place ses tours le long du chemin, on gagne des jetons à chaque ennemi éliminé, et on les réinvestit pour améliorer ses tours jusqu'au niveau 5. Si trop d'ennemis atteignent le casino, la partie est perdue.

## Les tours

<table>
<tr>
<th width="33%">Machine à sous</th>
<th width="33%">Roulette</th>
<th width="33%">Distributeur</th>
</tr>
<tr>
<td valign="top">

À chaque tir, les trois rouleaux tournent.

Rien : dégâts x1<br>
Paire : dégâts x2<br>
**Triplet : dégâts x4**

Chaque niveau augmente les chances de Paire et de Triplet.

</td>
<td valign="top">

Le joueur parie sur **Rouge** ou **Noir**, puis la roue tourne et frappe toute la zone.

Pari gagné : x1,5<br>
Pari perdu : x0,5<br>
**Vert : x5**

</td>
<td valign="top">

La tour fiable, sans hasard.

Elle tire des boules de chewing-gum en continu sur l'ennemi le plus proche. Utile pour tenir la ligne entre deux mauvais tirages.

</td>
</tr>
</table>

## Aperçu

<div align="center">
<img src="docs/media/tower_2_vague.gif" width="100%" alt="Vague de MiniBoss" />
<sub>Une vague de MiniBoss face aux machines à sous, aux roulettes et aux distributeurs.</sub>
</div>

<br>

<table>
<tr>
<td width="50%"><img src="docs/media/tower_1_placement.gif" width="100%" alt="Placement d'une tour" /></td>
<td width="50%"><img src="docs/media/tower_3_roulette.gif" width="100%" alt="Tour Roulette" /></td>
</tr>
<tr>
<td align="center"><sub>Placement d'une tour, avec sa portée affichée.</sub></td>
<td align="center"><sub>Menu de la tour Roulette et attaque de zone.</sub></td>
</tr>
</table>

Quatre types d'ennemis (petit, moyen, gros et rare) arrivent par trois portails. Chacun a ses PV, sa vitesse, ses dégâts au casino et sa récompense en jetons.

## Sous le capot

<details>
<summary><b>Les Data Assets</b></summary>
<br>

```
UTowerDataAsset                coût, dégâts, portée, cadence, bonus par niveau, sons
 ├─ USlotTowerDataAsset        % de Paire et de Triplet, multiplicateurs, projectiles
 ├─ URouletteTowerDataAsset    % de Vert, rayon de la zone
 └─ UGumballTowerDataAsset     projectile chewing-gum
UEnemyDataAsset                PV, vitesse, dégâts au casino, récompense
DT_Wave  (FWaveConfig)         ennemis, portail, délais, temps entre les vagues
```

</details>

<details>
<summary><b>Architecture</b></summary>
<br>

- `ATowerBase` est une classe abstraite : ciblage, cooldown, niveaux, aperçu de placement. Chaque tour ne redéfinit que `ExecuterAttaque()`.
- `AWaveManager` lit la Data Table, enchaîne vagues et entractes, et prévient le HUD par des delegates.
- `AGameMode_TD` gère les jetons, les PV du casino, la victoire et la défaite.

</details>

<details>
<summary><b>Stack technique</b></summary>
<br>

Unreal Engine 5.8 · C++ et Blueprints · Primary Data Assets, Data Tables · UMG · Niagara · Git LFS

</details>

## Jouer

Le jeu sera bientôt disponible sur itch.io.

<br>

<div align="center">
<sub>Sami Hajadi · UQAC 2026</sub>
</div>
