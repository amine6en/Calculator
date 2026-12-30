# Interpréteur d'un langage impératif à syntaxe française

## Présentation
Ce projet universitaire porte sur la conception d'un interpréteur pour un
langage impératif à syntaxe française, inspiré de Python. Il met en pratique
les principes fondamentaux de la théorie des langages et de l'interprétation.

## Fonctionnalités

| Catégorie      | Syntaxe                                        |
|----------------|------------------------------------------------|
| Entrées/sorties | `lire(x);` `ecrire(x);`                       |
| Affectation    | `x := 3;`                                      |
| Arithmétique   | `+` `-` `*` `/` et parenthèses                 |
| Comparaisons   | `==` `!=` `<` `<=` `>` `>=`                    |
| Logique        | `et` `ou` `non`                                |
| Condition      | `si ... alors ... sinon ... fsi`               |
| Boucle `tantque` | `tantque ... faire ... fait`                 |
| Boucle `pour`  | `pour i allant de 0 vers n faire ... fait`     |

Les instructions peuvent être imbriquées.

## Architecture
1. **Analyse lexicale** : découpage du code source en lexèmes.
2. **Analyse syntaxique** : vérification de la conformité à la grammaire.
3. **Arbre abstrait** : représentation structurée du programme.
4. **Évaluation** : parcours de l'arbre et calcul du résultat.

## Exemple
| Expression | Arbre abstrait | Résultat |
|------------|----------------|----------|
| `(8+6)*3`  | `*(+(8,6),3)`  | `42`     |

## Crédits
Le module `lecture_caracteres` a été écrit par P. Habraken et L. Mounier.

