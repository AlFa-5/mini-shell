# Mini Shell

Un mini shell écrit en C, supportant les commandes simples, les pipes et l'expansion des variables d'environnement.

## Fonctionnalités

- Exécution de commandes système simples
- Support des pipes (`|`)
- Gestion des variables d'environnement (`$VAR`)
- Gestion des signaux (`Ctrl+C`)

## Limites
- Aucun gestion terminaux
- Pas de commande interne
## Structure du projet
```text
mini-shell/
├─ include/ # fichiers header (.h)
│ └─ commande.h
├─ src/ # fichiers source (.c)
│ ├─ main.c
│ └─ commande.c
├─ bin/ # exécutables (ignoré par Git)
├─ Makefile # compilation
├─ README.md # ce fichier
└─ .gitignore # fichiers à ignorer par git
```


## Compilation

- Pour compiler le projet, il suffit de lancer : make
- L'exécutable mini-shell sera généré dans le dossier courant.

## Utilisation

./mini-shell

option : 
	-h : affiche l'aide
	-p <nom> : changer le nom affiché dans le prompt
