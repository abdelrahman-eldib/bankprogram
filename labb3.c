#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KONTON 200

typedef struct 
{
    int kontonummer;
    char efternamn[16];
    char fornamn[16];
    char losenord[11];
    double saldo;
} Konto;

void adminMeny(Konto konton[], int *antal, const char *filnamn);
void registreraKonton(Konto konton[], int *antal);
void skrivUtKonton(Konto konton[], int antal);
void skrivUtEttKonto(Konto k);
void sorteraKonton(Konto konton[], int antal);
void sokKonton(Konto konton[], int antal);
int sokKontonOchReturneraIndex(Konto konton[], int antal, int matchIndex[], int val);
void avregistreraKonto(Konto konton[], int *antal, const char *filnamn);
void anvandareMeny(Konto konton[], int *antal, const char *filnamn);
void sparaTillFil(Konto konton[], int antal, const char *filnamn);

int main()
{
    Konto konton[MAX_KONTON];
    int antal = 0;
    int menyVal = 0;
    char filnamn[100];

    printf("Ange filnamn: ");
    scanf("%99s", filnamn);

    FILE *fil = fopen(filnamn, "r");
    if (fil == NULL)
    {
        printf("Filen hittades inte - startar med tom lista.\n");
    }
    else
    {
        printf("Filen hittades - laser in konton...\n");
        while (antal < MAX_KONTON)
        {
            Konto temp;
            int read = fscanf(fil, "%d %15s %15s %10s %lf",
                              &temp.kontonummer,
                              temp.efternamn,
                              temp.fornamn,
                              temp.losenord,
                              &temp.saldo);
            if (read != 5)
                break;
            konton[antal++] = temp;
        }
        fclose(fil);
        printf("%d konton lasta fran filen.\n", antal);
    }

    while (menyVal != 3)
    {
        printf("\n(1) Logga in som admin\n");
        printf("(2) Logga in som anvandare\n");
        printf("(3) Avsluta\n");
        printf("\nAnge val: ");
        scanf("%d", &menyVal);

        switch (menyVal)
        {
            case 1:
                adminMeny(konton, &antal, filnamn);
                break;
            case 2:
                anvandareMeny(konton, &antal, filnamn);
                break;
            case 3:
                sparaTillFil(konton, antal, filnamn);
                printf("Programmet avslutas.\n");
                break;
            default:
                printf("Felaktigt val, forsok igen.\n");
        }
    }

    return 0;
}

void adminMeny(Konto konton[], int *antal, const char *filnamn)
{
    const char adminLosen[] = "******";
    char input[20];
    int forsok = 0;

    while (forsok < 3)
    {
        printf("Ange admin-losenordet (q for huvudmenyn): ");
        scanf("%19s", input);

        if (strcmp(input, "q") == 0)
            return;

        if (strcmp(input, adminLosen) == 0)
            break;

        printf("Felaktigt losenord.\n");
        forsok++;
    }

    if (forsok == 3)
    {
        printf("Tre felaktiga forsok. Tillbaka till huvudmenyn.\n");
        return;
    }

    int adminVal = 0;
    while (adminVal != 8)
    {
        printf("\n(1) Registrera nya konton\n");
        printf("(2) Skriva ut alla konton\n");
        printf("(3) Sortera konton\n");
        printf("(4) Soka efter konto\n");
        printf("(5) Avregistrera ett konto\n");
        printf("(6) Statistik\n");
        printf("(7) Overforing\n");
        printf("(8) Huvudmeny\n");
        printf("\nAnge val: ");
        scanf("%d", &adminVal);

        switch (adminVal)
        {
            case 1:
                printf("Registrera nya konton:\n");
                registreraKonton(konton, antal);
                break;
            case 2:
                skrivUtKonton(konton, *antal);
                break;
            case 3:
                sorteraKonton(konton, *antal);
                break;
            case 4:
                sokKonton(konton, *antal);
                break;
            case 5:
                avregistreraKonto(konton, antal, filnamn);
                break;
            case 6:
                printf("Denna funktion ar inte tillganglig an.\n");
                break;
            case 7:
                printf("Denna funktion ar inte tillganglig an.\n");
                break;
            case 8:
                printf("Atergar till huvudmenyn.\n");
                break;
            default:
                printf("Felaktigt val, forsok igen.\n");
        }
    }
}

void registreraKonton(Konto konton[], int *antal)
{
    if (*antal >= MAX_KONTON)
    {
        printf("Arrayen ar full. Kan inte lagga till fler konton.\n");
        return;
    }

    char input[20];
    while (1)
    {
        printf("Ange kontonummer (6 siffror, q for att avsluta): ");
        scanf("%19s", input);

        if (strcmp(input, "q") == 0)
            break;

        if (strlen(input) != 6)
        {
            printf("Kontonumret skall vara 6 siffror!\n");
            continue;
        }

        int kontonr = atoi(input);
        int finnsRedan = 0;

        for (int i = 0; i < *antal; i++)
        {
            if (konton[i].kontonummer == kontonr)
                finnsRedan = 1;
        }

        if (finnsRedan)
        {
            printf("Kontonumret finns redan\n");
            continue;
        }

        Konto nytt;
        nytt.kontonummer = kontonr;

        char namn[40];
        printf("Ange agare: ");
        getchar();
        fgets(namn, sizeof(namn), stdin);
        namn[strcspn(namn, "\n")] = 0;

        if (sscanf(namn, "%15s %15s", nytt.fornamn, nytt.efternamn) != 2)
        {
            printf("Felaktig inmatning. Ange for- och efternamn.\n");
            continue;
        }

        while (1)
        {
            printf("Ange losenord (6 tecken): ");
            scanf("%10s", nytt.losenord);
            if (strlen(nytt.losenord) == 6)
                break;
            printf("Felaktigt antal tecken.\n");
        }

        nytt.saldo = 0;
        konton[*antal] = nytt;
        (*antal)++;
    }
}

void skrivUtKonton(Konto konton[], int antal)
{
    if (antal == 0)
    {
        printf("Inga konton registrerade.\n");
        return;
    }

    printf("\nKonto-nr   Namn                   Saldo (kr)\n");
    printf("_____________________________________________\n");

    for (int i = 0; i < antal; i++)
    {
        skrivUtEttKonto(konton[i]);
    }
}

void skrivUtEttKonto(Konto k)
{
    char namn[32];
    snprintf(namn, sizeof(namn), "%s %s", k.fornamn, k.efternamn);
    printf("%06d   %-21s %10.0lf\n", k.kontonummer, namn, k.saldo);
}

void sorteraKonton(Konto konton[], int antal)
{
    if (antal < 2)
        return;

    int val;
    printf("Vill du sortera efter konto-nr (1), namn (2) eller saldo (3): ");
    scanf("%d", &val);

    for (int i = 0; i < antal - 1; i++)
    {
        for (int j = i + 1; j < antal; j++)
        {
            int byt = 0;

            if (val == 1)
            {
                if (konton[i].kontonummer > konton[j].kontonummer)
                {
                    byt = 1;
                }
            }
            else if (val == 2)
            {
                int cmpFornamn = strcmp(konton[i].fornamn, konton[j].fornamn);
                if (cmpFornamn > 0)
                {
                    byt = 1;
                }
                else if (cmpFornamn == 0)
                {
                    if (strcmp(konton[i].efternamn, konton[j].efternamn) > 0)
                    {
                        byt = 1;
                    }
                }
            }
            else if (val == 3)
            {
                if (konton[i].saldo > konton[j].saldo)
                {
                    byt = 1;
                }
            }
            else
            {
                printf("Felaktigt val.\n");
                return;
            }

            if (byt)
            {
                Konto temp = konton[i];
                konton[i] = konton[j];
                konton[j] = temp;
            }
        }
    }

    printf("Kontona har sorterats.\n");
}

void sokKonton(Konto konton[], int antal)
{
    if (antal == 0)
    {
        printf("Inga konton registrerade.\n");
        return;
    }

    int val;
    do
    {
        printf("\nValj sokalternativ:\n");
        printf("(1) konto-nr\n");
        printf("(2) namn\n");
        printf("(3) saldo\n");
        printf("(4) admin-meny\n");
        printf("Ange val: ");
        scanf("%d", &val);

        int hittad = 0;

        if (val == 1)
        {
            int nr;
            printf("Ange konto-nr: ");
            scanf("%d", &nr);

            for (int i = 0; i < antal; i++)
            {
                if (konton[i].kontonummer == nr)
                {
                    if (!hittad)
                    {
                        printf("\nKonto-nr   Namn                   Saldo (kr)\n");
                        printf("_____________________________________________\n");
                    }
                    skrivUtEttKonto(konton[i]);
                    hittad = 1;
                }
            }

            if (!hittad)
                printf("Kontonummer saknas.\n");
        }
        else if (val == 2)
        {
            char namn[32];
            printf("Ange sokstrang: ");
            scanf("%31s", namn);

            for (int i = 0; i < antal; i++)
            {
                char fulltNamn[64];
                snprintf(fulltNamn, sizeof(fulltNamn), "%s %s",
                         konton[i].fornamn, konton[i].efternamn);

                if (strstr(fulltNamn, namn))
                {
                    if (!hittad)
                    {
                        printf("\nKonto-nr   Namn                   Saldo (kr)\n");
                        printf("_____________________________________________\n");
                    }
                    skrivUtEttKonto(konton[i]);
                    hittad = 1;
                }
            }

            if (!hittad)
                printf("Inga konton matchade sokningen.\n");
        }
        else if (val == 3)
        {
            double min, max;
            printf("Ange min: ");
            scanf("%lf", &min);
            printf("Ange max: ");
            scanf("%lf", &max);

            for (int i = 0; i < antal; i++)
            {
                if (konton[i].saldo >= min && konton[i].saldo <= max)
                {
                    if (!hittad)
                    {
                        printf("\nKonto-nr   Namn                   Saldo (kr)\n");
                        printf("_____________________________________________\n");
                    }
                    skrivUtEttKonto(konton[i]);
                    hittad = 1;
                }
            }

            if (!hittad)
                printf("Inga konton inom detta saldointervall.\n");
        }
        else if (val == 4)
        {
            printf("Atergar till admin-meny.\n");
            break;
        }
        else
        {
            printf("Felaktigt val, forsok igen.\n");
        }

    } while (val != 4);
}

int sokKontonOchReturneraIndex(Konto konton[], int antal, int matchIndex[], int val)
{
    int matchCount = 0;

    if (val == 1)
    {
        int nr;
        printf("Ange konto-nr: ");
        scanf("%d", &nr);

        for (int i = 0; i < antal; i++)
        {
            if (konton[i].kontonummer == nr)
                matchIndex[matchCount++] = i;
        }
    }
    else if (val == 2)
    {
        char sokstrang[32];
        printf("Ange sokstrang: ");
        scanf("%31s", sokstrang);

        for (int i = 0; i < antal; i++)
        {
            char namn[64];
            snprintf(namn, sizeof(namn), "%s %s", konton[i].fornamn, konton[i].efternamn);
            if (strstr(namn, sokstrang))
                matchIndex[matchCount++] = i;
        }
    }
    else if (val == 3)
    {
        double min, max;
        printf("Ange min: ");
        scanf("%lf", &min);
        printf("Ange max: ");
        scanf("%lf", &max);

        for (int i = 0; i < antal; i++)
        {
            if (konton[i].saldo >= min && konton[i].saldo <= max)
                matchIndex[matchCount++] = i;
        }
    }

    return matchCount;
}

void avregistreraKonto(Konto konton[], int *antal, const char *filnamn)
{
    if (*antal == 0)
    {
        printf("Inga konton att avregistrera.\n");
        return;
    }

    int val;
    do
    {
        printf("\nFor att avregistrera behover du soka ut ett konto.\n");
        printf("Valj sokalternativ:\n");
        printf("(1) konto-nr\n");
        printf("(2) namn\n");
        printf("(3) saldo\n");
        printf("(4) admin-meny\n");
        printf("Ange val: ");
        scanf("%d", &val);

        if (val == 4)
        {
            printf("Atergar till admin-meny.\n");
            break;
        }

        int matchIndex[MAX_KONTON];
        int matchCount = sokKontonOchReturneraIndex(konton, *antal, matchIndex, val);
        
        if (matchCount == 0)
        {
            printf("\nInga konton hittades.\n");
        }
        else if (matchCount > 1)
        {
            printf("\nFlera konton matchade:\n");
            printf("Konto-nr   Namn                   Saldo (kr)\n");
            printf("_____________________________________________\n");
            for (int i = 0; i < matchCount; i++)
                skrivUtEttKonto(konton[matchIndex[i]]);
            printf("Du fick inte exakt ett konto!\n");
        }
        else
        {
            int i = matchIndex[0];
            printf("\nKonto-nr   Namn                   Saldo (kr)\n");
            printf("_____________________________________________\n");
            skrivUtEttKonto(konton[i]);

            if (konton[i].saldo != 0)
            {
                printf("Kontot har saldo och kan inte avregistreras.\n");
            }
            else
            {
                char svar;
                printf("Vill du avregistrera kontot? (j/n): ");
                scanf(" %c", &svar);

                if (svar == 'j' || svar == 'J')
                {
                    for (int j = i; j < *antal - 1; j++)
                        konton[j] = konton[j + 1];
                    (*antal)--;

                    sparaTillFil(konton, *antal, filnamn);
                    printf("Kontot har avregistrerats.\n");
                }
            }
        }

    } while (val != 4);
}

void anvandareMeny(Konto konton[], int *antal, const char *filnamn)
{
    if (*antal == 0)
    {
        printf("Inga konton registrerade.\n");
        return;
    }

    char input[20];
    int hittadIndex = -1;

    while (1)
    {
        printf("Ange konto (6 siffror, q for huvudmeny): ");
        scanf("%19s", input);

        if (strcmp(input, "q") == 0)
            return;

        if (strlen(input) != 6)
        {
            printf("Kontonumret ska vara 6 siffror.\n");
            continue;
        }

        int kontoNr = atoi(input);
        hittadIndex = -1;

        for (int i = 0; i < *antal; i++)
        {
            if (konton[i].kontonummer == kontoNr)
            {
                hittadIndex = i;
                break;
            }
        }

        if (hittadIndex == -1)
        {
            printf("Kontot saknas.\n");
            continue;
        }

        char losen[20];
        while (1)
        {
            printf("Ange losenord for konto %06d: ", kontoNr);
            scanf("%19s", losen);

            if (strcmp(losen, "q") == 0)
                return;

            if (strcmp(losen, konton[hittadIndex].losenord) == 0)
                break;

            printf("Felaktigt losenord.\n");
        }

        int val = 0;
        do
        {
            printf("\n(1) Skriv ut konto\n");
            printf("(2) Andra losenord\n");
            printf("(3) Andra saldo\n");
            printf("(4) Huvudmeny\n");
            printf("\nAnge val: ");
            scanf("%d", &val);

            switch (val)
            {
                case 1:
                    printf("\nKonto-nr   Namn                   Saldo (kr)\n");
                    printf("_____________________________________________\n");
                    skrivUtEttKonto(konton[hittadIndex]);
                    break;

                case 2:
                {
                    char nyttLosen[20];
                    while (1)
                    {
                        printf("Ange nytt losen (6 tecken): ");
                        scanf("%19s", nyttLosen);
                        if (strlen(nyttLosen) == 6)
                        {
                            strcpy(konton[hittadIndex].losenord, nyttLosen);
                            printf("Losenord uppdaterat.\n");
                            break;
                        }
                        printf("Felaktigt antal tecken.\n");
                    }

                    FILE *fil = fopen(filnamn, "w");
                    if (fil)
                    {
                        for (int i = 0; i < *antal; i++)
                        {
                            fprintf(fil, "%06d %s %s %s %.2lf\n",
                                    konton[i].kontonummer,
                                    konton[i].efternamn,
                                    konton[i].fornamn,
                                    konton[i].losenord,
                                    konton[i].saldo);
                        }
                        fclose(fil);
                    }
                    break;
                }

                case 3:
                {
                    double belopp;
                    int typ;

                    printf("Saldo: %.0lf kr\n", konton[hittadIndex].saldo);
                    printf("Insattning (1) eller uttag (2): ");
                    scanf("%d", &typ);

                    while (1)
                    {
                        printf("Belopp (kr): ");
                        scanf("%lf", &belopp);

                        if (typ == 1)
                        {
                            konton[hittadIndex].saldo += belopp;
                            printf("Saldo: %.0lf kr\n", konton[hittadIndex].saldo);
                            break;
                        }
                        else if (typ == 2)
                        {
                            if (belopp > konton[hittadIndex].saldo)
                            {
                                printf("Det saknas tackning.\n");
                                continue;
                            }
                            konton[hittadIndex].saldo -= belopp;
                            printf("Saldo: %.0lf kr\n", konton[hittadIndex].saldo);
                            break;
                        }
                        else
                        {
                            printf("Felaktigt val.\n");
                            break;
                        }
                    }

                    FILE *fil = fopen(filnamn, "w");
                    if (fil)
                    {
                        for (int i = 0; i < *antal; i++)
                        {
                            fprintf(fil, "%06d %s %s %s %.2lf\n",
                                    konton[i].kontonummer,
                                    konton[i].efternamn,
                                    konton[i].fornamn,
                                    konton[i].losenord,
                                    konton[i].saldo);
                        }
                        fclose(fil);
                    }

                    break;
                }

                case 4:
                    printf("Atergar till huvudmenyn.\n");
                    break;

                default:
                    printf("Felaktigt val.\n");
            }

        } while (val != 4);

        break;
    }
}

void sparaTillFil(Konto konton[], int antal, const char *filnamn)
{
    FILE *fil = fopen(filnamn, "w");
    if (fil == NULL)
    {
        printf("Kunde inte oppna filen for att spara.\n");
        return;
    }

    for (int i = 0; i < antal; i++)
    {
        fprintf(fil, "%06d %s %s %s %.2lf\n",
                konton[i].kontonummer,
                konton[i].efternamn,
                konton[i].fornamn,
                konton[i].losenord,
                konton[i].saldo);
    }

    fclose(fil);
}