# 🧩 push_swap — trier avec un jeu d’instructions limité

> Le défi n’est pas seulement de trier : c’est de produire une suite d’opérations aussi courte que possible.

![Aperçu animé de push_swap](./push_swap.gif)

## 🎯 Le défi

Le programme reçoit une liste d’entiers et manipule deux piles avec un ensemble restreint d’opérations (`sa`, `pb`, `ra`, `rra`, etc.). Il doit terminer avec la pile A triée, en limitant le nombre de mouvements.

Le dépôt sépare le parsing, les opérations communes, les petits cas et la stratégie pour les suites plus longues. Il comprend aussi le bonus `checker`, qui rejoue une suite d’opérations et vérifie son résultat.

## 🧠 Notions travaillées

- piles et invariants de données;
- validation d’arguments : doublons, nombres invalides et limites;
- conception d’une stratégie et coût des opérations;
- optimisation par choix des rotations;
- séparation entre générateur de solution et vérificateur.

## 🛠️ Compiler, trier et vérifier

```sh
cd push_swap
make
./push_swap 5 2 4 1 3
```

Pour construire le vérificateur et lui transmettre les opérations :

```sh
make bonus
./push_swap 5 2 4 1 3 | ./checker 5 2 4 1 3
```

Le projet comprend un visualiseur Python/Tkinter. La cible historique s’écrit `make vizualize` (orthographe du Makefile) et utilise également Ruby pour générer une entrée aléatoire.

## 📅 Repère historique

Projet réalisé en **2021**; la version archivée indique une validation à **125 %** selon le barème de l’époque. Les captures montrent l’algorithme, le visualiseur et une passe de tests.
