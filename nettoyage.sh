#!/bin/sh
# Retire du suivi Git les fichiers generes (.o, Makefile, configure...).
# Rien n'est efface du disque. A lancer a la racine du projet.

if [ "$(git branch --show-current)" = "main" ]; then
  echo "Vous etes sur main : passez d'abord sur votre branche."
  exit 1
fi
if [ -n "$(git status --porcelain)" ]; then
  echo "Il reste du travail non commite : git add, git commit, puis relancez."
  exit 1
fi

git rm -r -q --cached .     # Git oublie tous les fichiers
git add .                   # il les reprend, sauf ceux du .gitignore
git status --short          # D = retire du suivi

echo "Verifiez la liste. Creer le commit ? (o/n)"
read reponse
if [ "$reponse" = "o" ]; then
  git commit -q -m "Nettoyage des fichiers generes"
  echo "Termine. Faites maintenant : git push"
else
  git reset -q
  echo "Annule : rien n'a change."
fi
