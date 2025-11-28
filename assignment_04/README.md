# Assignment 04 - USB Keyboard Hotplug Module

## Description
Module kernel qui se charge automatiquement lors de la détection d'un clavier USB.

## Configuration
- **Classe USB:** HID (3)
- **Sous-classe:** Boot Interface (1)
- **Protocole:** Keyboard (1)

## Compilation
```bash
make
```

## Test manuel
```bash
sudo insmod main.ko
dmesg | tail -5
lsmod | grep main
sudo rmmod main
```

## Installation système (hotplug automatique)
```bash
sudo make install
```

## Vérification de l'alias hotplug
```bash
modinfo main.ko | grep alias
```

Résultat attendu:
```
alias: usb:v*p*d*dc*dsc*dp*ic03isc01ip01in*
```

