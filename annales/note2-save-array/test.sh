#!/bin/sh

TARGET=tests



#
# Ce placer dans le répertoire courant
#
TESTDIR="$(cd "$(dirname "$0}")" && pwd)"
cd "$TESTDIR"

#
# Conserver une trace de toutes les actions
#
LOG="test.log"
rm -f "$LOG"
touch "$LOG"

#
# Importer les fonctions communes à tous les tests
#
. ./fonctions.sh


#
# Compilation du programme.
#

annoncer "Compilation"
make clean
CFLAGS="-g -Wall -Wextra -Werror" make $TARGET >> $LOG 2>&1 || fail
coloredEcho "OK" green

NOTE=30

#
# Test "entrée/sortie"
#
annoncer "Execution du test"

NOTE_EXECUTION=$(./$TARGET 2>> $LOG)

if [ $? -eq 0 ]
then
  NOTE_EXECUTION=50
  coloredEcho "OK" green
else
  fail
fi

NOTE=$(($NOTE_EXECUTION+$NOTE))

annoncer "Execution Valgrind du test"
valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET >> $LOG 2>&1 || fail

NOTE=$(( $NOTE+20 ))
coloredEcho "OK" green

echo "$NOTE/100" > note.txt

exit 0
