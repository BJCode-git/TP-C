#!/bin/sh

TARGET=search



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
NOTE=0

annoncer "Compilation"
rm -f $TARGET
echo "gcc -o $TARGET $TARGET.c -Wall -Wextra -Werror"
gcc -o $TARGET $TARGET.c -Wall -Wextra -Werror >> $LOG 2>&1 || fail || exit 1
coloredEcho "OK" green

NOTE=0

#
# Test "entrée/sortie"
#
annoncer "Execution"


ADD_NOTE=10
annoncer "test 0"
./$TARGET "bonjour le monde." | diff test-0/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green

ADD_NOTE=10
annoncer "test 1"
./$TARGET "bonjouur le moonde." | diff test-1/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green

ADD_NOTE=20
annoncer "test 2"
./$TARGET "pourquoi??? parcke!" | diff test-2/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green

ADD_NOTE=20
annoncer "test 3"
./$TARGET "dhg t sdfh  l n ze tr" | diff test-3/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=20
annoncer "test 4"
./$TARGET "qu'y a-t-il dans l'antre du dragonn???? je ne saiis pas!" | diff test-4/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=20
annoncer "Execution Valgrind 4"
OUT=$(valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET "qu'y a-t-il dans l'antre du dragonn???? je ne saiis pas!")
if [ $? -ne 0 ]; then
  fail
fi
echo "$OUT" | diff test-4/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green




echo "$NOTE" > note.txt

if [ $NOTE -eq 100 ];
then
  exit 0
fi
exit 1
