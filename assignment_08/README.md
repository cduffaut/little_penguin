# Assignment 08 - Fix Buggy Code

## Description
Module qui inverse les chaînes de caractères via `/dev/reverse`.

## Bugs corrigés
1. **MODULE_LICENSE** : "LICENSE" → "GPL"
2. **myfd_init** : retournait 1 au lieu de 0/retval
3. **myfd_cleanup** : vide → ajouté misc_deregister
4. **Memory leak** : ajouté kfree(tmp)
5. **Buffer overflow** : str[size+1] → str[res]
6. **Type bug** : size_t t → int t (boucle infinie)
7. **Allocation** : PAGE_SIZE*2 → len+1 (optimisé)
8. **Coding style** : accolades, indentation

## Fonctionnement
Le module crée `/dev/reverse` qui inverse les strings.

## Test
```bash
sudo insmod main.ko
sudo chmod 666 /dev/reverse
echo "hello" > /dev/reverse
cat /dev/reverse  # Affiche "olleh"
sudo rmmod main
```
