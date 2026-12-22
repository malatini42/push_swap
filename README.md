# 🃏 push_swap · 42

**Tronc commun 2021 · Projet validé à 125 % à l’époque**

Comment trier une pile si l’on ne peut toucher que son sommet ? À 42, j’ai travaillé avec deux piles et onze instructions. Le programme écrit ses coups sur la sortie standard. Un second programme, le bonus `checker`, les rejoue et vérifie le résultat.

![Visualisation du tri des deux piles](push_swap.gif)

[Voir la vidéo du projet](https://youtu.be/Q-MtspTmFSs) · [Comprendre les corrections](correctif.md) · [Installation sous Windows avec WSL 2](WINDOWS.md)

## 🎯 Essayer en trois commandes

Depuis la racine du dépôt, avec Make et un compilateur C sur macOS, Linux ou Ubuntu sous WSL 2.

```sh
cd push_swap
make all bonus
./push_swap 3 1 2 | ./checker 3 1 2
```

Le résultat attendu est `OK`. Pour voir les instructions, lance uniquement `./push_swap 3 1 2`. Pour essayer ton propre tri, donne une instruction par ligne au vérificateur.

```sh
printf 'sa\n' | ./checker 2 1   # OK
printf 'pb\n' | ./checker 2 1   # KO, il reste un nombre dans B
printf 'xx\n' | ./checker 2 1   # Error, commande inconnue
```

## 🧠 Ce que le projet apprend

- **Listes chaînées** — déplacer le premier maillon de A vers B avec `pb`, sans recopier la pile.
- **Rangs** — remplacer mentalement chaque entier par le nombre de valeurs plus petites. Ainsi, `-20 90 4` devient `0 2 1`.
- **Coût des rotations** — garder une suite croissante dans A et chercher où réinsérer chaque élément de B. Trois rotations de A et deux de B peuvent tenir en trois coups avec `rr rr ra`.
- **Vérification indépendante** — si les deux programmes C partagent la même erreur, ils peuvent être d’accord à tort. Les tests rejouent aussi le tri en Python.

## 🔬 Tester et visualiser

Toujours dans le dossier `push_swap`, avec Python 3.

```sh
make test
python3 python_visualizer.py 7 3 1 6 2 5 4
make fclean
```

Le visualiseur nécessite Tkinter, installable sur macOS avec `brew install python-tk`. Les tests fonctionnent sans interface graphique. Les workflows de compilation, WSL et Norminette sont à lancement manuel.
