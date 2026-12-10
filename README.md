# ESC d'objet connecté

## Flashage du code

Pour flasher le code, il faut d'abord choisir sur quel ESP on injecte le code : WROVER ou WROOM.
Ensuite, il faut modifier la variable `BUILD_WROVER`, définie dans le fichier `main/Billatronic.c`.

- Pour flasher le WROVER :
  ```c
  #define BUILD_WROVER 1
  ```
- Pour flasher le WROOM :
  ```c
  #define BUILD_WROVER 0
  ```

Vous pouvez ensuite flasher l'ESP.

## Explication du projet

Les utilisateurs doivent deviner un code secret. Lorsqu'un utilisateur saisit son essai sur
le clavier à membrane, le code est chiffré, signé, puis envoyé par radio (ISM3, 433 MHz) à un
second module, qui le vérifie. Ce module allume une LED verte si le code est bon, ou une LED rouge
s'il est mauvais.

Le système est composé de deux modules séparés : l'émetteur (WROOM) et le récepteur (WROVER).

### ESP WROOM (l'émetteur)

L'ESP WROOM lit les touches pressées sur le clavier à membrane et garde le code saisi en mémoire.
Lorsque l'utilisateur appuie sur `#`, le message est chiffré, signé, puis envoyé par radio à
l'ESP WROVER. La touche `*` efface la saisie en cours.

### ESP WROVER (le récepteur)

L'ESP WROVER attend un paquet radio. Lorsqu'il en reçoit un, il procède ainsi :

1. Il vérifie la signature (MAC) pour s'assurer que le paquet n'a pas été falsifié.
2. Il vérifie le compteur pour refuser les paquets déjà reçus (protection contre le rejeu).
3. Il déchiffre le message.
4. Il compare le code reçu avec le code stocké.

Selon le résultat, il allume la LED verte (code correct) ou la LED rouge (code incorrect)
pendant environ 5 secondes.

### Sécurité

- **Chiffrement** : le code n'est pas transmis en clair.
- **Signature (MAC)** : elle garantit que le paquet provient bien de l'émetteur et qu'il n'a pas été modifié.
- **Compteur** : il change à chaque paquet, donc un paquet capturé ne peut pas être renvoyé plus tard
  (empêche les attaques par rejeu).

## Structure du code

Le point de départ du code est dans le fichier `main/Billatronic.c`. Selon l'ESP choisi, le programme se dirige vers le fichier correspondant : `wrover.c/.h` ou `wroom.c/.h`.

Chacun de ces fichiers contient la fonction qui sert de point de départ pour son ESP, ainsi que d'autres fonctions, expliquées à l'aide de commentaires dans le code.

### Arborescence du code

```text
main/
├── Billatronic.c   Point d'entrée du programme
├── encryption.c/.h Module de chiffrement utilisé pour la transmission des paquets RF
├── wroom.c/.h      Code utilisé par l'ESP WROOM
└── wrover.c/.h     Code utilisé par l'ESP WROVER

components/
├── ism3/           Code et SDK utilisés par le module de communication RF ISM3
├── Keypad/         Code utilisé par le clavier à membrane de l'ESP WROOM
└── led/            Code utilisé par les LED verte et rouge de l'ESP WROVER
```

## Explication du code

### wroom_main (wroom.c)

Le programme est une simple boucle `while` qui garde en mémoire le dernier caractère lu, afin d'éviter d'écrire plusieurs fois le même caractère pour une seule pression sur une touche.

Ensuite, un `switch` définit le comportement selon le caractère :

- `*` : vide le tampon et remet l'index d'écriture à 0.
- `#` : chiffre le message, puis envoie le paquet à l'autre module pour vérification.
- Tout autre caractère : il est ajouté au tampon.

Avant d'écrire, on vérifie que l'index ne dépasse pas la taille du tampon. Si c'est le cas, on réinitialise le tampon avant d'écrire.

### wrover_main (wrover.c)

Le programme attend la réception d'un message dans une boucle `while`. Lorsqu'un message est reçu et qu'aucune réponse n'est en cours d'affichage, il déchiffre le paquet, puis compare le message obtenu avec le code secret.

- Si la comparaison réussit, la LED verte s'allume pendant environ 5 secondes.
- Si elle échoue, la LED rouge s'allume pendant environ 5 secondes.

Une structure (`timer_helper_t`) garde en mémoire quelle LED est allumée et à quel moment elle doit être éteinte. À la fin de chaque itération de la boucle, on consulte cette structure pour savoir si une LED doit être éteinte.

### Chiffrement (encryption.c)

Le chiffrement est relativement simple, ce qui convient au contexte d'un escape room. Les paquets sont générés et chiffrés par `encrypt()`, puis vérifiés et déchiffrés par `decrypt()`.

#### Structure du paquet (64 octets)

| Octets | Contenu | Chiffré ? |
|---|---|---|
| 0 à 3 | Compteur de message | Non |
| 4 à 55 | Message (52 octets), chiffré avec un XOR et une rotation de bits | Oui |
| 56 à 63 | Signature MAC | Non |

#### Génération du paquet (`encrypt`)

1. Incrémenter le compteur de message.
2. Générer la graine de chiffrement à partir de la clé statique et du compteur.
3. Appliquer le XOR au message.
4. Faire la rotation de bits vers la gauche.
5. Générer la signature MAC sur le compteur et le message chiffré.

#### Vérification et déchiffrement (`decrypt`)

1. Vérifier la validité de la signature MAC.
2. Lire le compteur de message et vérifier qu'il est plus grand que le dernier reçu.
3. Générer la graine de chiffrement à partir de la clé statique et du compteur.
4. Faire la rotation de bits vers la droite.
5. Appliquer le XOR au message.

#### Limites

1. Le chiffrement (XOR et rotation) peut être brisé facilement par une personne qui s'y connaît en cryptographie.
2. Le compteur n'est pas sauvegardé : il repart de la même valeur à chaque redémarrage. Un ancien paquet capturé pourrait donc être rejoué après le redémarrage du récepteur.
3. Les clés sont écrites directement dans le code source.

## Note

Toutes les fonctions et structures sont aussi expliquées à l'aide des commentaires dans le code.