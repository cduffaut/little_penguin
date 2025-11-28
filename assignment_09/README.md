# Assignment 09 - /proc/mymounts

## Description
Module kernel qui crée `/proc/mymounts` listant tous les points de montage du système.

## Fonctionnement
- Accède au mount namespace actuel (`current->nsproxy->mnt_ns`)
- Parcourt le red-black tree des mounts (`ns->mounts`)
- Affiche le type de filesystem et le chemin de montage

## Structures utilisées
- `struct mnt_namespace` : namespace de mounts
- `struct mount` : représentation interne d'un mount
- Red-black tree pour stocker les mounts de manière efficace

## Compilation
```bash
make
```

## Utilisation
```bash
sudo insmod main.ko
cat /proc/mymounts
sudo rmmod main
```

## Exemple de sortie
```
rootfs     /
sysfs      /sys
proc       /proc
devtmpfs   /dev
ext4       /
tmpfs      /run
```

## Détails techniques
- Utilise `seq_file` API pour générer le fichier proc
- Parcourt le rbtree avec `rb_first()` et `rb_next()`
- Utilise `d_path()` pour obtenir le chemin complet
- Pas de locking explicite car lecture seule du namespace

