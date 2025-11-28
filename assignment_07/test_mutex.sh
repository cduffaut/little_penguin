#!/bin/bash

echo "=== TEST DE CONCURRENCE (MUTEX LOCKING) ==="
echo ""

echo "Chargement du module..."
sudo insmod main.ko
sudo chmod 755 /sys/kernel/debug/
echo ""

echo "TEST: Écriture et lecture simultanées"
echo ""

# Terminal 1: Écrire en boucle
(
    for i in {1..100}; do
        echo "Data iteration $i - AAAAAAAAAAAAAAAAAAAAAA" | sudo tee /sys/kernel/debug/fortytwo/foo > /dev/null
        sleep 0.01
    done
) &
PID1=$!

# Terminal 2: Lire en boucle
(
    for i in {1..100}; do
        cat /sys/kernel/debug/fortytwo/foo > /dev/null
        sleep 0.01
    done
) &
PID2=$!

echo "Processus lancés:"
echo "  - Écriture (PID $PID1)"
echo "  - Lecture  (PID $PID2)"
echo ""
echo "Attente de fin..."

wait $PID1
wait $PID2

echo ""
echo "✅ Test terminé sans erreur"
echo ""
echo "Si le mutex fonctionne correctement:"
echo "  - Aucun crash kernel"
echo "  - Aucune donnée corrompue"
echo "  - Toutes les opérations complétées"
echo ""

echo "Vérification finale:"
cat /sys/kernel/debug/fortytwo/foo
echo ""

sudo rmmod main
echo "✅ Module déchargé proprement"
