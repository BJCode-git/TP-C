#!/bin/sh

TARGET=sort-array
NOTE=0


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
make clean >> $LOG 2>&1
make $TARGET >> $LOG 2>&1 || fail
coloredEcho "OK" green

NOTE=20




#
# Tests avec erreur, groupe 1
#

annoncer "test erreur 1"
./$TARGET >> $LOG 2>&1
if [ $? -ne 1 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=25

annoncer "test erreur 2"
./$TARGET "test-1/in" >> $LOG 2>&1
if [ $? -ne 1 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=28





#
# Tests réussis
#

test()
{
  # $1 : dossier test
  annoncer "$1"
  ./$TARGET "$1/in" "$1/student-out" >> $LOG 2>&1 || fail
  diff -Z -B "$1/out" "$1/student-out" >> $LOG || fail
  coloredEcho "OK" green
}


test "test-1"
NOTE=40


test "test-2"
NOTE=45

test "test-3"
NOTE=50




#
# Tests avec erreur, groupe 2
#



annoncer "test erreur 3"
./$TARGET "ce-fichier-n'existe pas" "/tmp/fichier-sortie-quelconque" >> $LOG 2>&1
if [ $? -ne 2 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=55

annoncer "test erreur 4"

./$TARGET "test-1/in" "/imposible n'existe pas/out" >> $LOG 2>&1
if [ $? -ne 3 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=60


annoncer "test erreur format"
./$TARGET test-4/in test-4/out >> $LOG 2>&1
if [ $? -ne 4 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=65






#
# Tests d'erreur avec valgrind
#



annoncer "test erreur 3 (avec valgrind)"
valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET "ce-fichier-n'existe pas" "/tmp/fichier-sortie-quelconque" >> $LOG 2>&1
if [ $? -ne 2 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=78

annoncer "test erreur 4 (avec valgrind)"

valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET test-0/in "/imposible n'existe pas/out" >> $LOG 2>&1
if [ $? -ne 3 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=80

annoncer "test erreur format (avec valgrind)"
valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET test-4/in test-4/out >> $LOG 2>&1
if [ $? -ne 4 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=85




#
# Tests réussis avec valgrind
#

test_valgrind()
{
  # $1 : dossier test
  annoncer "$1"
  valgrind --error-exitcode=43 --leak-check=full -q ./$TARGET \
    "$1/in" "$1/student-out" >> $LOG 2>&1 || fail

  diff -Z -B "$1/out" "$1/student-out" >> $LOG 2>&1 || fail
  coloredEcho "OK" green
}


test_valgrind "test-3"






success

exit 0
