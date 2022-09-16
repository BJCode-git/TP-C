#include <stdio.h>

int getScore(int nb_quilles, int somme){

  if(nb_quilles==1)
    return somme;
  else 
    return nb_quilles;
}

int newScore(int score, int points){
  score+= points;

  if(score > 50)
    score = 25;

  return  score;
}

int isWin(int score){
  return score==50;
}

int main(void) {
  int score = 0;
  int nbLancer = 0;
  while(!isWin(score)) {

    nbLancer++;
    printf("🎳\nNombre de quilles tombées? ");
    int nbQuilles;
    scanf("%i", &nbQuilles);
    printf("Somme des points des quilles tombées? ");
    int sumQuilles;
    scanf("%i", &sumQuilles);

    int points = getScore(nbQuilles, sumQuilles);

    score = newScore(score, points);

    printf("Vous avez renversé %d quilles dont la somme des"
           " points fait %d, vous marquez donc %d points\n"
           "Votre score est maintenant de %d\n",
           nbQuilles, sumQuilles, points, score);
  }
  printf("Gagné 🏆 🎉 (en %d lancers)\n", nbLancer);

  return 0;
}
