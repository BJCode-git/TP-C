#!/bin/sh

TARGET=code-barres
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

annoncer "Compilation du programme code-barres"
make clean >> $LOG 2>&1
make $TARGET >> $LOG 2>&1 || fail
coloredEcho "OK" green

NOTE=20


annoncer "Compilation du programme tests"
make tests >> $LOG 2>&1 || fail
coloredEcho "OK" green

NOTE=25


#
# Tests avec erreur
#

annoncer "test erreur 1"
./$TARGET >> $LOG 2>&1
if [ $? -ne 1 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=30

annoncer "test erreur 2"
$VALGRIND ./$TARGET "ce-fichier-n'existe pas" "/tmp/fichier-sortie-quelconque" >> $LOG 2>&1
if [ $? -ne 2 ]; then
  fail
fi
coloredEcho "OK" green

annoncer "test erreur 2 bis"
$VALGRIND ./$TARGET "ce-fichier-n'existe pas" >> $LOG 2>&1
if [ $? -ne 2 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=35

annoncer "test erreur 3"
$VALGRIND ./$TARGET "test-1/in" "/imposible n'existe pas/out" >> $LOG 2>&1
if [ $? -ne 3 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=40



# Fonctions utilitaires
test()
{
  # $1 : dossier test
  annoncer "$1"
  $VALGRIND ./$TARGET "$1/in" "$1/your-out" >> $LOG 2>&1 || fail
  diff --ignore-trailing-space "$1/out" "$1/your-out" >> $LOG || fail
  coloredEcho "OK" green
}

test_stdout()
{
  # $1 : dossier test
  annoncer "$1 vers stdout"
  $VALGRIND ./$TARGET "$1/in" > "$1/your-out" 2>&1 || fail
  cat "$1/your-out" >> $LOG
  diff --ignore-trailing-space "$1/out" "$1/your-out" >> $LOG || fail
  coloredEcho "OK" green
}



annoncer "PARTIE 1 (utilisation du code V1)"

#
# Tests réussis
#


test "test-0"
NOTE=45

test "test-1"
NOTE=50

test_stdout "test-1"

test "test-2"
NOTE=60


annoncer "test-3  (erreur format)"
$VALGRIND ./$TARGET "test-3/in" >> $LOG 2>&1
if [ $? -ne 4 ]; then
  fail
fi
coloredEcho "OK" green
NOTE=65


# Tests avec le programme tests.c
annoncer "test.c : Test 0"
$VALGRIND ./tests 0 >> $LOG || fail
coloredEcho "OK" green
NOTE=70

annoncer "test.c : Test 1"
$VALGRIND ./tests 1 >> $LOG || fail
coloredEcho "OK" green
NOTE=80

annoncer "PARTIE 2 spread > 1"

test "test-4"
NOTE=85

test "test-5"
NOTE=90


annoncer "PARTIE 2 (utilisation du code V1 ou V2)"

test "test-6"
NOTE=95

test "test-7"
NOTE=100

success
exit 0
