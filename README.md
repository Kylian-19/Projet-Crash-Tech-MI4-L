# Projet-Crash-Test-MI4-L
## Cy Tech : Projet Crash Tech du groupe PréIng2 MI4-L

L’objectif de ce projet est de réaliser un programme permettant
d’observer des statistiques liées aux accidents de la route survenus
en France entre 2005 et 2024.

Pour cela, nous avons à disposition un fichier de données .csv
contenant les détails (gravités, victimes, véhicules impliqués, …) de
tous les accidents déclarés survenus en France. Ces données sont
réélles et ont été récupérées sur le site de l’Observatoire Nationnal
de la Sécurité Routière.

Lors de l’execution du programme, l’utilisateur devra
obligatoirement indiquer deux arguments :
• Le type de traitement souhaité (détaillé plus bas )
• Le fichier de données

➢ Voici les trois traitement possibles :



### Mode YEAR_DATA

Si l’utilisateur choisi le mode YEAR_DATA, alors le programme doit
fournir des statistiques d’accidents par année.

➢ Pour chaque année entre 2005 et 2024 (comprises), le
programme doit pouvoir donner :

• Le nombre d’accidents total

• Les nombres des différents types de severités (nombre de
morts, blessés legers, etc… )

➢ Plus exactement, le programme fera le traitement et demandera
à l’utilisateur, via un menu, quelle est l’année pour laquelle il
souhaite consulter les statistiques. L’utilisateur pourra regarder
autant d’années qu’il le souhaite et quittera le programme
lorsqu’il a fini sa consultation.

Ligne de commande :
`./crashTech YEAR_DATA data.csv`


### Mode AGE_DATA








