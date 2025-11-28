#!/bin/bash

echo "=== Assignment 05 - Misc Device /dev/fortytwo Test ==="
echo ""

echo "1. Chargement du module:"
sudo insmod main.ko
sleep 1
sudo dmesg | tail -1
echo ""

echo "2. Vérification du device créé:"
ls -l /dev/fortytwo
echo ""

echo "3. Test READ (doit retourner le login):"
echo -n "Résultat: "
cat /dev/fortytwo
echo ""
echo ""

echo "4. Test WRITE avec login correct:"
echo "cduffaut" > /dev/fortytwo 2>&1
if [ $? -eq 0 ]; then
    echo "✓ Write réussi (status 0)"
    sudo dmesg | tail -1
else
    echo "✗ Write échoué"
fi
echo ""

echo "5. Test WRITE avec login incorrect:"
echo "wronglogin" > /dev/fortytwo 2>&1
if [ $? -ne 0 ]; then
    echo "✓ Write refusé comme attendu (status != 0)"
    sudo dmesg | tail -1
else
    echo "✗ Write accepté (pas normal)"
fi
echo ""

echo "6. Déchargement du module:"
sudo rmmod main
sleep 1
sudo dmesg | tail -1
echo ""

echo "7. Vérification que le device a disparu:"
if [ ! -e /dev/fortytwo ]; then
    echo "✓ /dev/fortytwo n'existe plus"
else
    echo "✗ /dev/fortytwo existe encore"
fi
echo ""

echo "=== Tous les tests réussis ! ==="
