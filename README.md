                This project has been created as part of the 42 curriculum by <massah>.

Description:

    Minitalk est un projet visant à introduire les notions de client et de serveur du cursus 42.

    Son objectif est d'établir une communication entre deux terminaux, un serveur et un
    client, en utilisant uniquement deux signaux UNIX : SIGUSR1 et SIGUSR2. Le serveur, une fois lancé, reçoit les informations nécessaires pour reconstituer le message entré par l'utilisateur côté client.
    Pour ce faire, la stratégie consiste à lire le message côté client bit par bit puis à l'envoyer sous cette forme au serveur, qui le retranscrit ensuite en caractères ASCII ou UTF-8.

    Concrètement, chaque caractère du message est décomposé en 8 bits. Le client envoie un signal SIGUSR1 pour un bit à 0 et SIGUSR2 pour un bit à 1. Le serveur reçoit ces signaux et reconstruit le caractère en combinant les bits reçus.

Fonctionnalités:

    Dans le cadre de la validation de la partie bonus du projet, deux fonctionnalités ont été ajoutées :

    - Accusé de réception côté client
    - Gestion des caractères non ASCII (Unicode)

Instructions:

1) Cloner le dépôt  
2) Compiler avec make  
3) Exécuter le programme serveur, qui affichera son PID et sera en attente de signal :
    ./serveur
4) Dans un nouvel onglet du terminal, exécuter le programme client avec le PID affiché par le serveur ainsi que le message à envoyer :  
    ./client 1058 "Bonjour"

    Le message s'affichera côté serveur et un accusé de réception s'affichera côté client (si le bonus est implémenté).

Ressources:

- Sujet officiel Minitalk (42)  
- Manuel Linux  
- Koor.fr  
- manpagesfr.free.fr

Utilisation de l’IA:

    Des outils d’intelligence artificielle ont été utilisés pour :

    1) Comprendre les fonctions introduites par le sujet (signal, sigaction, ...)  
    2) Effectuer une relecture du code  

    Toutes les décisions algorithmiques, l’implémentation, les tests et la validation finale ont été réalisés manuellement.