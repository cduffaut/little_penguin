#!/bin/bash

echo "=== Assignment 04 - USB Keyboard Hotplug Test ==="
echo ""

echo "1. Vérification du module compilé:"
modinfo ./main.ko | grep -E "filename|description|author|alias"
echo ""

echo "2. Chargement du module:"
sudo insmod main.ko
sleep 1
echo ""

echo "3. Vérification que le driver USB est enregistré:"
lsmod | grep main
sudo dmesg | tail -3
echo ""

echo "4. Vérification des périphériques USB (clavier):"
lsusb -v 2>/dev/null | grep -A 5 "bInterfaceProtocol.*1 Keyboard" | head -10
echo ""

echo "5. Déchargement du module:"
sudo rmmod main
sleep 1
sudo dmesg | tail -2
echo ""

echo "=== Test terminé avec succès ==="
