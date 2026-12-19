# Gamble TD

Un tower defense sur le thème du casino, que j'ai fait sous Unreal Engine 5 en C++ pour un cours à l'UQAC (2026).

<img src="docs/media/tower_2_vague.gif" width="640" alt="Une vague de MiniBoss face aux tours" />

Des champignons et des crapauds sortent de trois portails et avancent vers le casino. On place des tours le long du chemin, chaque ennemi tué rapporte des jetons, et ces jetons servent à acheter, améliorer (jusqu'au niveau 5) ou revendre les tours. Si trop d'ennemis arrivent au casino, la partie est perdue.

La consigne du TP était que tout l'équilibrage passe par des Data Assets et une Data Table. Les stats des tours, des ennemis et des vagues se modifient donc dans l'éditeur, sans recompiler.

## Les tours

J'ai voulu que le hasard joue sur les dégâts, comme au casino.

| Machine à sous | Roulette | Distributeur |
|---|---|---|
| Trois rouleaux tournent à chaque tir. Rien donne x1, une paire x2, trois identiques x4. Les niveaux augmentent les chances de paire et de triplet. | On choisit rouge ou noir, puis la roue frappe toute la zone. Gagné x1,5, perdu x0,5, vert x5. | Pas de hasard. Elle tire des boules de chewing-gum en continu sur l'ennemi le plus proche. |

<img src="docs/media/tower_1_placement.gif" width="420" alt="Placement d'une tour" /> <img src="docs/media/tower_3_roulette.gif" width="420" alt="Tour Roulette" />

Il y a quatre types d'ennemis (petit, moyen, gros et rare) avec chacun leurs PV, leur vitesse, leurs dégâts et leur récompense, plus un MiniBoss.

Pour y jouer, la version Windows se télécharge sur https://imas-01.itch.io/gamble-td
