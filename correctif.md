# Comprendre les corrections de push_swap

Comparaison avec la révision `6ba908d`. Les extraits sont abrégés. La note de 2021 concerne la version rendue à l’école.

## 1. Une rotation qui faisait tomber le vérificateur

`printf 'rb\n' | ./checker 1` provoquait une erreur de segmentation. La structure B existait, mais son premier maillon était absent. Avec un seul maillon, une rotation pouvait aussi faire perdre le sommet.

```c
// Avant
if (!sta)
    return ;

// Après
if (!sta || !sta->first || !sta->first->next)
    return ;
```

Le C évalue les conditions de gauche à droite. Chaque test protège le suivant. Pour `rr`, chaque pile décide séparément si elle peut tourner. Un transfert depuis une pile vide est également une instruction valide sans effet.

## 2. Contrôler le nombre avant le débordement

L’entrée `18446744073709551616` était acceptée sur le Mac de test. Vérifier la valeur finale arrive trop tard si la multiplication a déjà débordé.

```c
// Avant
result = result * 10 + (str[i++] - '0');

// Après
if (result > (limit - (*str - '0')) / 10)
    error(mem);
result = result * 10 + (*str++ - '0');
```

La limite de magnitude vaut 2 147 483 648 pour un entier négatif sur 32 bits, contre 2 147 483 647 pour un positif. Un argument vide est refusé même au milieu de plusieurs arguments. On cherche les doublons en parcourant la liste pendant l’insertion. Le coût total de cette vérification passe de cubique à quadratique.

## 3. Lire une instruction sans accumuler une ligne arbitraire

Avant, une dernière ligne sans saut de ligne pouvait être ignorée. Un octet nul au milieu de la commande pouvait masquer la fin de la ligne.

```c
// Avant
while (get_next_line(0, &action_messages, mem))
    execute_read_action(action_messages, mem);

// Après, à la fin de la boucle de lecture par blocs
if (count < 0 || length)
    error(mem);
```

Le nouveau lecteur conserve au maximum trois caractères et un terminateur. Il accepte les instructions coupées entre deux blocs, reprend après une interruption et distingue une fin de fichier propre d’une erreur de lecture. Un flux vide est valide. Chaque commande présente doit finir par un saut de ligne.

## 4. Chercher des rotations communes

Auparavant, chaque pile choisissait sa direction la plus courte. Si A a cinq éléments et doit avancer de trois positions, elle peut aussi reculer de deux. Si B doit avancer de trois, choisir deux sens opposés coûte cinq coups. Trois `rr` suffisent en avançant ensemble.

Le tri compare les quatre couples de directions, calcule les longueurs une fois par recherche et écarte les candidats dont le déplacement de B suffit déjà à égaler le meilleur coût. Les rangs sont calculés directement, sans allouer de copie triée de la pile.

| Taille | Médiane avant | Médiane après | Maximum avant | Maximum après |
| --- | ---: | ---: | ---: | ---: |
| 100 | 564,5 | 563 | 610 | 576 |
| 500 | 5 055,5 | 5 031 | 5 333 | 5 335 |

Échantillon reproductible du testeur avec Python, `random.Random(42)`, puis huit appels à `sample(range(size), size)` pour 100 et huit pour 500. Un choix local moins cher change les étapes suivantes. La troisième série de 500 passe de 5 135 à 5 335 coups. Ces mesures ne garantissent donc aucun optimum global.

## 5. Refaire les vérifications

Depuis la racine du dépôt, avec Norminette 3.3.60 et Python 3 installés.

```sh
make -C push_swap test
norminette push_swap/srcs
```

Les 228 tris incluent toutes les permutations de 1 à 5 éléments. Le testeur vérifie aussi 246 flux de commandes et 42 entrées invalides. Une seconde implémentation en Python rejoue les mouvements sur deux listes. Les tests ont été exécutés sur macOS et Debian ARM64, puis sous AddressSanitizer et UndefinedBehaviorSanitizer sur macOS. Le parcours Windows via WSL reste à vérifier sur un poste Windows.
