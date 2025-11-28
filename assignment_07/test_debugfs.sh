#!/bin/bash

echo "=== Assignment 07 - debugfs Interface Test ==="
echo ""

echo "0. Nettoyage préalable:"
sudo rmmod main 2>/dev/null || true
echo "Module déchargé si présent"
echo ""

echo "1. Chargement du module:"
sudo insmod main.ko
sudo dmesg | tail -2
echo ""

echo "2. Vérification du répertoire:"
sudo ls -la /sys/kernel/debug/fortytwo/
echo ""

echo "3. Test fichier ID (read):"
sudo cat /sys/kernel/debug/fortytwo/id
echo ""

echo "4. Test fichier ID (write correct):"
echo "cduffaut" | sudo tee /sys/kernel/debug/fortytwo/id > /dev/null
if [ $? -eq 0 ]; then
    echo "✓ Write réussi"
else
    echo "✗ Write échoué"
fi
echo ""

echo "5. Test fichier ID (write incorrect):"
echo "wronglogin" | sudo tee /sys/kernel/debug/fortytwo/id > /dev/null 2>&1
if [ $? -ne 0 ]; then
    echo "✓ Write refusé comme attendu"
else
    echo "✗ Write accepté (pas normal)"
fi
echo ""

echo "6. Test fichier JIFFIES:"
echo -n "Première lecture: "
J1=$(sudo cat /sys/kernel/debug/fortytwo/jiffies)
echo $J1
sleep 1
echo -n "Seconde lecture (1s après): "
J2=$(sudo cat /sys/kernel/debug/fortytwo/jiffies)
echo $J2
if [ $J2 -gt $J1 ]; then
    echo "✓ Jiffies incrementé correctement"
else
    echo "✗ Problème avec jiffies"
fi
echo ""

echo "7. Test fichier FOO (write/read):"
echo "Test data for foo file" | sudo tee /sys/kernel/debug/fortytwo/foo > /dev/null
echo -n "Lecture: "
sudo cat /sys/kernel/debug/fortytwo/foo
echo ""

echo "8. Test fichier FOO (data persistante):"
echo
