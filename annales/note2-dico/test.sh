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
gcc -o $TARGET $TARGET.c -g -Wall -Wextra -Werror -Wno-implicit-fallthrough  >> $LOG 2>&1 || fail || exit 1
coloredEcho "OK" green

NOTE=25

#
# Test "entrée/sortie"
#
annoncer "Execution"

ADD_NOTE=5
annoncer "test erreur 0"
./$TARGET 2> /dev/null
if [ $? -ne 1 ]; then
  fail
fi
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green

ADD_NOTE=5
annoncer "test erreur 1"
#chmod 000 liste.de.mots.francais.frgut.txt
#./$TARGET a 2> /dev/null
#if [ $? -ne 1 ]; then
#  fail
#fi
NOTE=$(( $NOTE+$ADD_NOTE ))
#chmod 644 liste.de.mots.francais.frgut.txt
coloredEcho "OK (non effectué sur le serveur)" green



ADD_NOTE=6
annoncer "test 0"
valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET a | diff test-0/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=6
annoncer "test 1"
valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET programmaphobie | diff test-1/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=6
annoncer "test 2"
./$TARGET programmation | diff test-2/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=5
annoncer "test 3"
./$TARGET programmat | diff test-3/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=5
annoncer "test 4"
./$TARGET program | diff test-4/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green

ADD_NOTE=5
annoncer "test 5"
./$TARGET armi | diff test-5/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green





ADD_NOTE=3
annoncer "Execution Valgrind erreur 0"
valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET 2> /dev/null
if [ $? -ne 1 ]; then
  fail
fi
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green

ADD_NOTE=3
annoncer "Execution Valgrind erreur 1"
#chmod 000 liste.de.mots.francais.frgut.txt
#valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET a 2> /dev/null
#if [ $? -ne 1 ]; then
#  fail
#fi
NOTE=$(( $NOTE+$ADD_NOTE ))
#chmod 644 liste.de.mots.francais.frgut.txt
coloredEcho "OK (non exécuté sur le serveur)" green




ADD_NOTE=10
annoncer "Execution Valgrind 0"
OUT=$(valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET a)
if [ $? -ne 0 ]; then
  fail
fi
echo "$OUT" | diff test-0/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=4
annoncer "Execution Valgrind 1"
OUT=$(valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET programmaphobie)
if [ $? -ne 0 ]; then
  fail
fi
echo "$OUT" | diff test-1/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=4
annoncer "Execution Valgrind 2"
OUT=$(valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET programmation)
if [ $? -ne 0 ]; then
  fail
fi
echo "$OUT" | diff test-2/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green



ADD_NOTE=4
annoncer "Execution Valgrind 3"
OUT=$(valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET programmat)
if [ $? -ne 0 ]; then
  fail
fi
echo "$OUT" | diff test-3/out - || fail
NOTE=$(( $NOTE+$ADD_NOTE ))
coloredEcho "OK" green


ADD_NOTE=4
annoncer "Execution Valgrind 4"
OUT=$(valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET program)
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
