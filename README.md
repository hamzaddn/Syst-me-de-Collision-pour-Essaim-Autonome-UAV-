# 🚁 Détection de Collision — Essaim de Drones UAV
 
Un système de détection en temps réel de la paire de drones la plus proche dans un essaim de **10 000 drones autonomes**, écrit en C avec arithmétique pure des pointeurs.
 
---
 
## 📌 Le problème
 
Chaque milliseconde, les capteurs radar génèrent les coordonnées 3D (x, y, z) de 10 000 drones qui volent dans le même espace aérien. Le système doit identifier instantanément les deux drones les plus proches l'un de l'autre pour déclencher une manœuvre d'évitement avant qu'ils ne se percutent.
 
L'approche naïve (comparer chaque drone avec tous les autres) effectue **~50 millions de calculs par milliseconde** — beaucoup trop pour le processeur embarqué.
 
---
 
## ⚙️ L'algorithme
 
La solution combine deux étapes pour atteindre une complexité **O(n log n)** :
 
### Étape 1 — QuickSort sur l'axe X
Tous les drones sont triés par coordonnée X croissante. Après le tri, les drones proches dans l'espace sont aussi proches dans le tableau, ce qui permet une recherche locale.
 
### Étape 2 — Fenêtre glissante (Sweep Line)
Un pointeur gauche définit la fenêtre active. Pour chaque drone `i`, on ne compare qu'avec les drones dans cette fenêtre. Un drone `j` est exclu dès que :
 
```
x[i] - x[j] > min_dist
```
 
Car si l'écart sur X seul dépasse déjà la meilleure distance connue, la vraie distance 3D sera forcément plus grande — inutile de calculer Y et Z.
 
### Optimisation — Distances au carré
`sqrt()` est coûteux en calcul. Toutes les comparaisons utilisent des **distances au carré**, et `sqrt()` n'est appelé qu'**une seule fois** sur le résultat final.
 
---
 
## 📊 Comparaison des performances
 
| Approche | Complexité | Opérations (N=10 000) | Résultat |
|---|---|---|---|
| Méthode naïve | O(N²) | ~50 000 000 | 
| Notre algorithme | O(N log N) | ~600 000 |

---
 
