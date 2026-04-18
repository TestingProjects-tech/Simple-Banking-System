#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Compte
{
    int Nbrcompte;
    char nom[50];
    float balance;
};

struct Compte comptes[1000];
int nbcmpts = 0;
int Comptesexistants[1000];
int code;

int nbrcompteunique()
{
    int num;
    int unique;
    do
    {
        unique = 1;
        num = 1000 + rand() % 9000;
        for (int i = 0; i < nbcmpts; i++)
        {
            if (Comptesexistants[i] == num)
            {
                unique = 0;
                break;
            }
        }
    } while (!unique);
    Comptesexistants[nbcmpts] = num;
    return num;
}

int trouvercompte(int code)
{
    for (int i=0; i<nbcmpts; i++)
    {
        if (comptes[i].Nbrcompte==code)
            return i;
    }
    return -1;
}

void chargercomptes()
{
    FILE *f = fopen("comptes.txt", "r");
    if (f == NULL)
    {
        printf("Aucune sauvegarde trouvee.\n");
        return;
    }
    while (fscanf(f, "%d %s %f", &comptes[nbcmpts].Nbrcompte, comptes[nbcmpts].nom, &comptes[nbcmpts].balance) == 3)
    {
        Comptesexistants[nbcmpts] = comptes[nbcmpts].Nbrcompte;
        nbcmpts++;
    }
    fclose(f);
    printf("%d compte(s) charge(s) depuis la sauvegarde.\n", nbcmpts);
}

void creecompte()
{
    if (nbcmpts >= 1000)
    {
        printf("Limite de comptes atteinte!\n");
        return;
    }
    printf("Taper votre nom et prenom:\n");
    scanf(" %[^\n]", comptes[nbcmpts].nom);
    comptes[nbcmpts].balance = 0;
    comptes[nbcmpts].Nbrcompte = nbrcompteunique();
    printf("%d/%s Balance:%.2fDT\n", comptes[nbcmpts].Nbrcompte, comptes[nbcmpts].nom, comptes[nbcmpts].balance);
    nbcmpts++;
}

void deposer()
{
    float dip;
    printf("Saisir votre numero de compte:\n");
    scanf("%d", &code);
    int idx = trouvercompte(code);
    if (idx == -1)
    {
        printf("Compte introuvable!\n");
        return;
    }
    printf("Saisir le montant a deposer:\n");
    scanf("%f", &dip);
    if (dip <= 0)
    {
        printf("Montant invalide!\n");
        return;
    }
    comptes[idx].balance += dip;
    printf("Nouveau solde: %.2fDT\n", comptes[idx].balance);
}

void retirer()
{
    float ret;
    printf("Saisir votre numero de compte:\n");
    scanf("%d", &code);
    int idx = trouvercompte(code);
    if (idx == -1)
    {
        printf("Compte introuvable!\n");
        return;
    }
    printf("Saisir le montant a retirer:\n");
    scanf("%f", &ret);
    if (ret <= 0)
    {
        printf("Montant invalide!\n");
        return;
    }
    if (ret > comptes[idx].balance)
    {
        printf("Solde insuffisant!\n");
        return;
    }
    comptes[idx].balance -= ret;
    printf("Nouveau solde: %.2fDT\n", comptes[idx].balance);
}

void affichecompte()
{
    printf("Saisir votre numero de compte:\n");
    scanf("%d", &code);
    int idx = trouvercompte(code);
    if (idx == -1)
    {
        printf("Compte introuvable!\n");
        return;
    }
    printf("%d/%s Balance:%.2fDT\n", comptes[idx].Nbrcompte, comptes[idx].nom, comptes[idx].balance);
}

void sauveguarder()
{
    FILE *f = fopen("comptes.txt", "w");
    if (f == NULL)
    {
        printf("Erreur lors de la sauveguarde!\n");
        return;
    }
    for (int i = 0; i < nbcmpts; i++)
    {
        fprintf(f, "%d %s %.2f\n", comptes[i].Nbrcompte, comptes[i].nom, comptes[i].balance);
    }
    fclose(f);
    printf("Donnees sauvegardees avec succes!\n");
}

int main()
{
    srand(time(NULL));
    chargercomptes();
    int choice;
    do
    {
        printf("\nChoisir une option:\n1.Cree un compte / 2.Deposer de l'argent / 3.Retirer de l'argent / 4.Afficher un compte / 5.Sauveguarder les donnees / 6.Quitter\n");
        scanf("%d", &choice);
        if (choice < 1 || choice > 6)
        {
            do
            {
                printf("Choix invalide!\n");
                printf("Choisir une option:\n1.Cree un compte / 2.Deposer de l'argent / 3.Retirer de l'argent / 4.Afficher un compte / 5.Sauveguarder les donnees / 6.Quitter\n ");
                scanf("%d", &choice);
            } while (choice < 1 || choice > 6);
        }
        switch (choice)
        {
            case 1: creecompte();
            break;
            case 2: deposer();
            break;
            case 3: retirer(); 
            break;
            case 4: affichecompte(); 
            break;
            case 5: sauveguarder(); 
            break;
            case 6: exit(0); 
            break;
        }
    }
    while (choice != 6);
    return 0;
}