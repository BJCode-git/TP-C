
# Shape-Invaders, TP Noté 4h

Le TP noté consiste à ajouter des fonctionnalités au jeu 'shape-invaders' (dont le code est disponible ici : https://git.unistra.fr/bramas/shape-invaders).

Tout d'abord, il faut cloner le projet git dans le dossier `note3/` de votre dossier d'exercices (ou bien le déplacer là)
```bash
cd MesExercicesC
mkdir -p note3
git clone https://git.unistra.fr/bramas/shape-invaders
```
Supprimez le dossier .git qui se trouve dans le dossier shape-invaders
```bash
cd shape-invaders
rm -rf .git
```
afin de correctement ajouter l'ensemble des fichiers du projet à votre propre dossier exercice:
```bash
git add .
git commit -am "shape-invaders"
```

Ensuite, vous pouvez ajouter les fonctionnalités suivantes au jeu:

* Ajouter une options `-h` qui affiche l'aide du programme (avec les options disponibles). Cette aide doit aussi être affichée si l'utilisateur entre une option invalide.
	-> ok
* Ajouter une option `-v` qui permet de choisir le nombre de vies initiales du joueur. Par défaut, le nombre de vies est de 3.
	-> ok
* Modifier la structure `object_t` afin de pouvoir gérer plusieurs types d'objets (par exemple, un ennemi, une balle ennemi, un bonus, etc.). Pour le moment on considère les objets existants comme des ennemis, et vous devez ajouter une génération aléatoire (moins fréquente) de bonus de vie. Lors de l'affichage d'un objet, faire en sorte que les bonus de vie s'affiche différemment des ennemis (choisir une forme différente ou une couleur différente). Lors de la collision entre un bonus et le joueur, le joueur gagne une vie.
	-> ok
* Ajouter un nouveau type de bonus (généré aléatoirement aussi avec sa propre forme et/ou couleur) permetant au joueur de se déplacer un peu plus vite. Chaque prise de bonus de vitesse augment la vitesse du joueur de 20%. N'hésitez pas à modifier les structures et pensez à sauvegarder et charger cette information dans les fichiers de sauvegarde.
	-> ok
* Ajouter un test dans `tests.c` permettant de tester une des fonctions de collision. 
	-> ~ok 
* Faire en sorte que l'option difficulté du jeu influe sur la probabilité d'apparition des ennemis et des bonus. Faire en sorte que la probabilité d'apparition des ennemis augmente au fil du temps.
	-> ok
* Ajouter un code de triche! Si la personne choisit comme fichier de sauvegarde "shapeofyou.ed" le joueur ne perd jamais de vie (une collision avec un ennemi détruit l'ennemi).
	-> ok
* Si le joueur choisit le fichier de sauvegarde qui contient "pacman", le joueur peut traverser les murs (il peut sortir de l'écran par un côté et réapparaître par l'autre). 
	-> ok

* Faire en sorte que le joueur puisse tirer plusieurs balles en rafale. Il dispose d'un chargeur de 3 balles et peut les tirer rapidement (en appuyant rapidement sur espace).  Si le joueur n'a plus de balles, il ne peut pas tirer. Chaque balle réaparait 1 seconde (ou un peu moins à voir à l'usage) après être utilisée. Attention, si le joueur tire très rapidement 3 balles, elles doivent toute réaparaitre dans le chargeur aussi rapidement (et pas une toutes les secondes). Afficher l'état du chargeur (nombre de balles restantes) dans la fenêtre du jeu. Le temps de recharge et la taille du chargeur peuvent être augmenter par des bonus.
	-> ok

* Ajouter un type de balle. En appuyant sur la touche Entrée le type de balle peut être modifié. Il y a 3 types de balles: normale, explosive et laser. La balle normale est la balle de base. La balle explosive détruit tous les ennemis dans un rayon de 100 pixels autour du première ennemi touché. La balle laser détruit tous les ennemis sur la ligne horizontale de la balle. Chaque type de balle a une couleur différente. Chaque type de balle a un temps de recharge différent (la balle normale est la plus rapide). Chaque type de balle a un nombre de balles dans le chargeur différent.
	-> ok


* Ajouter la possibilité de joueur à deux joueurs sur le même clavier (l'autre joueur utilise d'autres touches).
* Ajouter la possibilité de jouer en réseau.
* Faire le jeu en 3D et le vendre sur Steam.