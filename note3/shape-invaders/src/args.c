#include "args.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int parse_args(int argc, char **argv, options_t *opt){

    opt->difficulty = 1;
    opt->save_path = NULL;
    opt->load_path = NULL;
    opt->is_fixed_x = 0;

  int index;
  int c;

  opterr = 0;

  while ((c = getopt (argc, argv, "d:s:xl:")) != -1)
    switch (c)
      {
      case 'x':
        opt->is_fixed_x = 1;
        break;
      case 'd':
        opt->difficulty = atoi(optarg);
        break;
      case 's':
        opt->save_path = optarg;
        break;
      case 'l':
        opt->load_path = optarg;
        break;
      case '?':
        if (optopt == 'd' || optopt == 's')
          fprintf (stderr, "Option -%c requires an argument.\n", optopt);
        else if (isprint (optopt))
          fprintf (stderr, "Unknown option `-%c'.\n", optopt);
        else
          fprintf (stderr,
                   "Unknown option character `\\x%x'.\n",
                   optopt);
        exit(1);
      default:
        exit(1);
      }


  for (index = optind; index < argc; index++)
    printf ("Non-option argument %s\n", argv[index]);
  return 0;

}