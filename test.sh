#!/bin/sh

TARGET=main
./main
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
# 1- Compilation du programme.
#

annoncer "Compilation without -Werror: Warnings are accepted"
rm $TARGET
make $TARGET >> $LOG 2>&1 || fail
coloredEcho "OK" green



#
#2-  Test "entrée/sortie"
#
for dir in $(find ./test-* -maxdepth 1 -type d -printf "%f\n"); do
  annoncer "Test entrée/sortie : $dir"
  test_entree_sortie_args_novalgrind $dir/in $dir/out test_diff $TARGET
 
  
  
done

#

 


#
#4- Test temps d'execution
#


#
#5- Compilation avec -Werror
#
annoncer "Compilation with -Werror: Warnings are errors!"
rm $TARGET
make WERROR=1 $TARGET >> $LOG 2>&1 || fail
coloredEcho "OK" green
# bravo !
success()

exit 0

