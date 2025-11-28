# Assignment 07 - debugfs Interface

## Description
Création d'une interface debugfs dans `/sys/kernel/debug/fortytwo/` avec 3 fichiers virtuels.

## Structure
```
/sys/kernel/debug/fortytwo/
├── id        (rw-rw-rw-)  Login étudiant
├── jiffies   (r--r--r--)  Timer kernel
└── foo       (rw-r--r--)  Stockage 1 page
```

## Fichiers

### id
- **Lecture** : Retourne le login étudiant
- **Écriture** : Vérifie que l'entrée correspond au login
- Permissions : 0666 (accessible par tous)
```bash
cat /sys/kernel/debug/fortytwo/id
echo "cduffaut" > /sys/kernel/debug/fortytwo/id
```

### jiffies
- **Lecture seule** : Retourne la valeur actuelle de `jiffies` (timer kernel)
- Permissions : 0444 (lecture seule)
- La valeur augmente à chaque lecture
```bash
cat /sys/kernel/debug/fortytwo/jiffies
```

### foo
- **Lecture/Écriture** : Stocke jusqu'à 1 page (PAGE_SIZE) de données
- **Locking** : Protégé par mutex pour accès concurrents
- Permissions : 0644 (root write, all read)
```bash
echo "Hello" > /sys/kernel/debug/fortytwo/foo
cat /sys/kernel/debug/fortytwo/foo
```

## Compilation
```bash
make
```

## Utilisation

### Charger
```bash
sudo insmod main.ko
ls -la /sys/kernel/debug/fortytwo/
```

### Tests
```bash
# Test ID
cat /sys/kernel/debug/fortytwo/id

# Test JIFFIES (valeurs différentes)
cat /sys/kernel/debug/fortytwo/jiffies
sleep 1
cat /sys/kernel/debug/fortytwo/jiffies

# Test FOO
echo "test data" > /sys/kernel/debug/fortytwo/foo
cat /sys/kernel/debug/fortytwo/foo
```

### Décharger
```bash
sudo rmmod main
```

## Détails techniques

### Locking (foo)
- Utilise un **mutex** (`DEFINE_MUTEX`) pour protéger les accès concurrents
- `mutex_lock()` avant chaque opération
- `mutex_unlock()` après chaque opération
- Empêche les race conditions lors d'accès simultanés

### jiffies
- Variable kernel globale qui s'incrémente à chaque tick d'horloge
- Représente le nombre de ticks depuis le boot
- Utilisé pour mesurer le temps dans le kernel

### debugfs vs sysfs vs procfs
- **debugfs** : Pour le debugging, pas pour la production
- Simplifié, pas de contraintes strictes de stabilité API
- Monté dans `/sys/kernel/debug/`

## Note importante
Le sujet demande d'utiliser `chown` pour rendre le répertoire lisible globalement.
Les permissions des fichiers (0666, 0444, 0644) gèrent déjà l'accès.

Si nécessaire :
```bash
sudo chmod 755 /sys/kernel/debug/fortytwo
```
