#include "args.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void printhelp(){
  printf("Shape invaders \n" \
  "\t -h : affiche l\'aide \n" \
  "\t -v nombre : nombre de vies initiales \n" \
  "\t -s fichier : sauver données de jeu dans fichier \n" \
  "\t -l fichier : charger données de jeu depuis fichier \n" \
  "\t -x : fixe la coordonnée x (pas de mouvement horizontal) \n" \
  );
}

int parse_args(int argc, char **argv, options_t *opt){

    opt->difficulty = 1;
    opt->save_path = NULL;
    opt->load_path = NULL;
    opt->is_fixed_x = 0;

    opt->initial_life = 3 ;
    opt->triche_active = 0;
    opt->wall_pass = 0;

  int index;
  int c;

  opterr = 0;

  while ((c = getopt (argc, argv, "hv:d:s:xl:")) != -1)
    switch (c){
      case 'h':
        printhelp();
        break;
      case 'v':
        opt->initial_life = atoi(optarg);
        break;
      case 'x':
        opt->is_fixed_x = 1;
        break;
      case 'd':
        opt->difficulty = atoi(optarg);
        break;
      case 's':
        opt->save_path = optarg; 
        if(strcmp(opt->save_path,"shapeofyou.ed")==0)
          opt->triche_active=1;
        else if(strcmp(opt->save_path,"pacman")==0)
          opt->wall_pass=1;
        break;
      case 'l':
        opt->load_path = optarg;
        break;
      case '?':
        if (optopt == 'd' || optopt == 's' || optopt=='v' )
          fprintf (stderr, "Option -%c requires an argument.\n", optopt);
        else if (isprint (optopt))
          fprintf (stderr, "Unknown option `-%c'.\n", optopt);
        else
          fprintf (stderr,
                   "Unknown option character `\\x%x'.\n",
                   optopt);
        printhelp();
        exit(1);
      default:
      printhelp();
        exit(1);
  }


  for (index = optind; index < argc; index++)
    printf ("Non-option argument %s\n", argv[index]);
  return 0;

}