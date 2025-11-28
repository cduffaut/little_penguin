# Little Penguin 

### [1] This evaluation must be made in the student's home-made linux distribution
# cmd:
ssh cduffaut@192.168.64.6
uname -r 
!= du kernel Ubuntu standard qui serait en 6.8.0-XX-generic.

### [2] Assignment 00:
## *Kernel origin*: Is the kernel from git://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git ?
# cmds:
cd ~/linux # affiche la liste des dépôts distants configurés pour le dépôt Git courant
git remote -v # affiche que le dossier ~/linux contient une copie locale du code source du noyau Linux officiel
## *Configuration*: Check the CONFIG_LOCALVERSION_AUTO in the config file. It must be enabled.
# cmds: (sur VM Mac depuis le dossier Little Penguin)
grep LOCALVERSION_AUTO assignment_00/kernel.config 

### [3] Assignment 01:
## *Hard stuff*: Compile, insert and remove the module. Check the kernel log too see if the module is correct.
# cmds:
cd ~/little_penguin/assignment_01
make
sudo insmod main.ko
dmesg | tail -2
# [xxx] Hello world!

sudo rmmod main
dmesg | tail -1
# [xxx] Cleaning up module.

### [4] Assignment 02:
## *Thor, god of thunder*: Check the log for the version line. Is thor_kernel in ?
# cmds: 
cd ../assignment_02 # [on the MAC terminal]
cat boot_log_thor.txt | grep "Linux version"
*on voit bien 'thor_kernel' dans la version du kernel*
## *We love patches*: Thor, god of thunder
# cmds:
cat boot_log_thor.txt | grep "thor_kernel"
## *We love patches*: We love patches
# cmds:
cat 0001-kernel-Add-thor_kernel-to-EXTRAVERSION.patch
*Il contient :*
*- Un message de commit conforme : "kernel: Add thor_kernel to EXTRAVERSION"*
*- La ligne Signed-off-by pour le DCO*
*- Le diff montrant la modification du Makefile"*

# [SI DEMO]:
- Reboot la VM
- GRUB → Advanced options → thor_kernel
- uname -r

### [5] Assignment 03:
## *Love pedantic*:
- 1: Check the coding style of the file. (There is a script for that.)
*reboot la vm*
cd ../assignment_03 
~/linux-next/linux-next/scripts/checkpatch.pl --no-tree -f main.c --strict
- 2: Check the debugs level too (info must remain info, debug must remain debug.)
cduffaut@cduffaut:~/little_penguin/assignment_03$ grep "pr_" main.c
		pr_info("We slept a long time!");

### [6] Assignment 04:
# *A keyboard ? What for ?*: Ask the student to explain his rule_file, how it's working. The student must do a demo of his module.
# cmds:
cd ../assignment_04
cat main.c | grep -A 10 "usb_device_id"
make
./test_hotplug.sh
Le module se charge, enregistre le driver USB, détecte le clavier, et se décharge proprement. Tout fonctionne.
# Nettoyer les anciens logs
sudo rm -f /tmp/usb_keyboard.log
# Identifier le clavier
for dev in /dev/input/event*; do
    INFO=$(udevadm info --query=property --name=$dev | grep "ID_INPUT_KEYBOARD=1")
    if [ -n "$INFO" ]; then
        echo "Clavier: $dev"
    fi
done
# Declencher l'evenement
sudo udevadm trigger /sys/class/input/event3
# Verifier le log
cat /tmp/usb_keyboard.log

### [7] Assignment 05:
# *A real kernel developer*: Is the misc_device /dev/fortytwo created on insertion and deleted when the module is removed ?
cd ../assignment_05 # (VM)
ls -l /dev/fortytwo # montre: pas de device avant chargement
make clean # si besoin
make 
sudo insmod main.ko # charge le module
dmesg | tail -1 # le device est enregistre
ls -l /dev/fortytwo # check que /dev/fortytwo a bien été créé
cat /dev/fortytwo # Il retourne bien mon login
sudo rmmod main # decharge le module
dmesg | tail -1 # le device à été unregistred
ls -l /dev/fortytwo # le device n'existe plus

# *readFTW*: Do the following tests:
cat /dev/fortytwo must return the student id
echo 123 > /dev/fortytwo must return an error 'Invalid argument'
echo -n cduffaut > /dev/fortytwo must work.

### [8] Assignment 06:
# *Terminator*: Is the kernel a linux-next one ? 
# cmds:
uname -r # VM terminal
cd ../assignment_06 # MAC terminal
cat boot_log_linux_next.txt | grep "Linux version" # MAC terminal, affiche le boot log
cd ~/linux-next/linux-next # VM terminal
git remote -v # montre l'origine du git
# *Terminator*: Ask the student what's the difference between the mainline and a linux-next kernel. It's not that hard. At all.
# explications:
Mainline = Production, stable, testé
Linux-next = Développement, bleeding-edge, nouveautés

### [9] Assignment 07:
# *Creation and Deletion*: Is the directory /sys/kernel/debug/fortytwo created on insertion and deleted on removal ? Are the files foo, id and jiffies in it ?
# cmds: 
cd .../assignment_07/ # VM
sudo ls -l /sys/kernel/debug/fortytwo # Le répertoire n'existe pas avant de charger le module
sudo insmod main.ko # charger le module
dmesg | tail -1
sudo rmmod main # decharger le module
dmesg | tail -1
# *Creation and Deletion*: Are the files foo, id and jiffies in it ?
# cmds: 
sudo ls -l /sys/kernel/debug/fortytwo/
# *Id*: The id file should have the same behavior as Assignment 05. Test it !
# cmds:
sudo insmod main.ko # charger le module
sudo cat /sys/kernel/debug/fortytwo/id
echo "wronglogin" > /sys/kernel/debug/fortytwo/id # invalid argument
echo -n "cduffaut" > /sys/kernel/debug/fortytwo/id # pas d'erreurs
# *Jiffies*: Test the write on the file, should come with an error. 
# cmds: 
echo "123" > /sys/kernel/debug/fortytwo/jiffies # permission denied bc READ_0NLY

# *Jiffies*: Test the read, should return the numbers of tick since the system booted.
# cmds:
cat /sys/kernel/debug/fortytwo/jiffies
*wait 2seconds*
cat /sys/kernel/debug/fortytwo/jiffies
# *Fly, you foo*: Test the foo file:
# cmds:
echo "test_user" > /sys/kernel/debug/fortytwo/foo # regular user (error)
sudo sh -c 'echo "Hello from root" > /sys/kernel/debug/fortytwo/foo' # root (OK)
sudo cat /sys/kernel/debug/fortytwo/foo # check
cat /sys/kernel/debug/fortytwo/foo # read by a non root user
# *Fly, you foo*: tests du locking:
*Ouvrir un deuxième terminal en SSH*
# cmds:
executer ./test_mutex.sh 
cat main.c | grep -A 30 "static ssize_t foo_write" # to show the mutex

### [10] Assignment 08: 
# *Coding style, again ?!*: Check the coding style of the student code.
# cmds:
cd ~/little_penguin/assignment_08
~/linux-next/linux-next/scripts/checkpatch.pl --no-tree -f main.c --strict
# *Indiana Jones Theme*: Check the behavior of the student code
# cmds:
make
sudo insmod main.ko
ls -l /dev/reverse # module crée
echo "Hello" | sudo tee /dev/reverse # écrire une str
sudo cat /dev/reverse
sudo rmmod main
dmesg | tail -1
*explication*
(cat main.c)
Crée un misc device /dev/reverse
Lors d'un write() : Stocke la string dans un buffer
Lors d'un read() : Retourne la string inversée
Ex:
Write "ABC" → Stocke "ABC"
Read → Retourne "CBA"
### [11] Assignment 09: 
# *Almost real*: Check the behavior of student module.
# cmds:
cd ~/little_penguin/assignment_09
make
sudo insmod main.ko
dmesg | tail -1
ls -l /proc/mymounts # fichier crée
cat /proc/mymounts # affiche les mounts points
cat /proc/mounts | head -10 # comparer
cat /proc/mymounts | head -10 
sudo rmmod main # decharger
dmesg | tail -1
ls -l /proc/mymounts
sudo rmmod main
dmesg | tail -1
~/linux-next/linux-next/scripts/checkpatch.pl --no-tree -f main.c --strict # coding style
*explication*
Le module parcourt la liste kernel des mount points et affiche pour chacun :
Le nom du filesystem (ex: 'sysfs')
Le point de montage (ex: '/sys')