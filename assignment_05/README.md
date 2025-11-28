# Assignment 05 - Misc Character Device Driver

## Description
Création d'un character device `/dev/fortytwo` utilisant l'interface misc device.

## Fonctionnalités

### READ
```bash
cat /dev/fortytwo
```
Retourne le login étudiant : **cduffaut**

### WRITE
```bash
echo "cduffaut" > /dev/fortytwo
```
- Si l'entrée correspond au login → Succès (retourne 0)
- Sinon → Erreur EINVAL (retourne -1)

## Fichiers
- `main.c` - Code source du driver
- `Makefile` - Compilation
- `test_fortytwo.sh` - Tests automatisés
- `test_results.txt` - Résultats

## Compilation
```bash
make
```

## Utilisation

### Charger le module
```bash
sudo insmod main.ko
ls -l /dev/fortytwo
```

### Tester
```bash
# Lecture
cat /dev/fortytwo

# Écriture correcte
echo "cduffaut" > /dev/fortytwo && echo "OK"

# Écriture incorrecte
echo "wrong" > /dev/fortytwo && echo "OK" || echo "ERREUR (attendu)"
```

### Décharger
```bash
sudo rmmod main
```

## Détails techniques

### Structure misc_device
- **Minor number** : MISC_DYNAMIC_MINOR (attribution automatique)
- **Nom** : "fortytwo"
- **Permissions** : 0666 (rw-rw-rw-)

### File operations
- `.read` : fortytwo_read() - Utilise copy_to_user()
- `.write` : fortytwo_write() - Utilise copy_from_user()

### Sécurité
- copy_to_user/copy_from_user pour éviter les accès mémoire invalides
- Vérification des limites de taille
- Validation stricte de l'entrée

## Logs kernel
```bash
# Chargement
fortytwo: Device registered at /dev/fortytwo

# Write correct
fortytwo: Correct login!

# Write incorrect
fortytwo: Invalid login!

# Déchargement
fortytwo: Device unregistered
```
