#include <stdio.h>
#include <string.h>
#include <math.h>
#pragma warning (disable : 4996 6031)

enum {
    TAILLE_MAX_ETU = 50,
    NB_UE_PAR_SEMESTRE = 6,
    MAX_ELEVES = 100,
    NB_SEMESTRES = 6
};

typedef struct {
    float note;
    int est_enregistree;
    char RCUE[4];
} UE;

typedef struct {
    UE no_ue[NB_UE_PAR_SEMESTRE];
    char statut[20];
} Semestre;

typedef struct {
    char prenom[TAILLE_MAX_ETU];
    char nom[TAILLE_MAX_ETU];
    int id;
    int semestre_actuel;
    int est_defaillant;
    int demission;
    Semestre cursus_complet[NB_SEMESTRES];
} Etudiant;

/*
   Enregistre un nouvel étudiant dans le tableau.
   Vérifie si le nombre max n'est pas atteint ET si le nom est unique puis
   initialise le semestre 1 à "en cours" (il peut débuter son année scolaire). */
int inscription(Etudiant etudiant[], char prenom[TAILLE_MAX_ETU], char nom[TAILLE_MAX_ETU], int compteur_etudiant) {
    if (compteur_etudiant < MAX_ELEVES) {
        for (int i = 0; i < compteur_etudiant; i++) {
            if (strcmp(etudiant[i].prenom, prenom) == 0 && strcmp(etudiant[i].nom, nom) == 0) {
                printf("Nom incorrect\n");
                return 0;
            }
        }
        strcpy(etudiant[compteur_etudiant].prenom, prenom);
        strcpy(etudiant[compteur_etudiant].nom, nom);
        etudiant[compteur_etudiant].id = compteur_etudiant + 1;
        etudiant[compteur_etudiant].semestre_actuel = 1;
        strcpy(etudiant[compteur_etudiant].cursus_complet[0].statut, "en cours");
        for (int i = 0; i < NB_UE_PAR_SEMESTRE; i++) {
            etudiant[compteur_etudiant].cursus_complet[0].no_ue[i].est_enregistree = 0;
        }
        printf("Inscription enregistree (%d)\n", etudiant[compteur_etudiant].id);
        etudiant[compteur_etudiant].est_defaillant = 0;
        etudiant[compteur_etudiant].demission = 0;
        return 1;
    }
    printf("Nombre max d'étudiants atteint\n");
    return 0;
}

/*
   Affiche la liste de tous les étudiants enregistrés au
   format "ID - Prenom Nom - Semestre Actuel - Statut du semestre" */
void etudiants(Etudiant etudiant[], int compteur_etudiants) {
    for (int i = 0; i < compteur_etudiants; i++) {
        int no_semestre = etudiant[i].semestre_actuel - 1;
        printf("%i - %s %s - S%i - %s\n",
            etudiant[i].id,
            etudiant[i].prenom,
            etudiant[i].nom,
            etudiant[i].semestre_actuel,
            etudiant[i].cursus_complet[no_semestre].statut);
    }
}

/*
   Vérifie si l'étudiant est toujours en formation (précondition).
   Donne automatiquement le statut provisoire (AJ/ADM) pour mieux travailler lors des jurys.*/
void note(Etudiant etudiant[], int compteur) {
    int id, ue;
    float note_val;
    scanf("%i %i %f", &id, &ue, &note_val);

    if (id < 1 || id > compteur) {
        printf("Identifiant incorrect\n");
        return;
    }

    char *statut_actuel = etudiant[id - 1].cursus_complet[etudiant[id - 1].semestre_actuel - 1].statut;
    if (etudiant[id - 1].est_defaillant == 1 ||
        etudiant[id - 1].demission == 1 ||
        strcmp(statut_actuel, "ajourne") == 0 ||
        strcmp(statut_actuel, "diplome") == 0 ||
        strcmp(statut_actuel, "") == 0) {
        printf("Etudiant hors formation\n");
        return;
    }
    else if (note_val < 0 || note_val > 20) {
        printf("Note incorrecte\n");
    }
    else {
        int sem_idx = etudiant[id - 1].semestre_actuel - 1;
        etudiant[id - 1].cursus_complet[sem_idx].no_ue[ue - 1].note = note_val;
        etudiant[id - 1].cursus_complet[sem_idx].no_ue[ue - 1].est_enregistree = 1;
        strcpy(etudiant[id - 1].cursus_complet[sem_idx].no_ue[ue - 1].RCUE, note_val < 10 ? "AJ" : "ADM");
        printf("Note enregistree\n");
    }
}

/*
   Calcule et affiche la ligne Bx (Bilan Annuel) avec les moyennes compensées.*/
void afficher_ligne_bilan(Etudiant *e, int sem_pair_idx) {
    int num_bilan = (sem_pair_idx + 1) / 2;
    char *statut_final = e->cursus_complet[sem_pair_idx].statut;

    printf("B%d - ", num_bilan);

    for (int j = 0; j < NB_UE_PAR_SEMESTRE; j++) {
        UE *u_impair = &e->cursus_complet[sem_pair_idx - 1].no_ue[j];
        UE *u_pair = &e->cursus_complet[sem_pair_idx].no_ue[j];

        if (u_impair->est_enregistree && u_pair->est_enregistree) {
            float moy = (u_impair->note + u_pair->note) / 2.0f;
            char code_bilan[4];

            if (moy >= 10.0f) strcpy(code_bilan, "ADM");
            else if (moy < 8.0f) strcpy(code_bilan, "AJB");
            else strcpy(code_bilan, "AJ");

            if (strncmp(u_impair->RCUE, "ADS", 3) == 0 || strncmp(u_pair->RCUE, "ADS", 3) == 0) {
                strcpy(code_bilan, "ADS");
            }
            printf("%.1f (%s)", floorf(moy * 10) / 10, code_bilan);
        } else {
            printf("* (*)");
        }

        if (j < NB_UE_PAR_SEMESTRE - 1) printf(" - ");
    }

    if (strcmp(statut_final, "ajourne") == 0 || strcmp(statut_final, "diplome") == 0) {
         printf(" - %s\n", statut_final);
    } else {
        printf(" -\n");
    }
}

/*
   Affiche le cursus complet d'un étudiant :
   (les semestres et appelle la fonction annexe pour les bilans) */
void cursus(Etudiant etudiant[], int compteur) {
    int id;
    scanf("%i", &id);
    if (id <= compteur && id > 0) {
        int id_e = id - 1;
        printf("%d %s %s\n", etudiant[id_e].id, etudiant[id_e].prenom, etudiant[id_e].nom);

        for (int i = 0; i < etudiant[id_e].semestre_actuel; i++) {
            printf("S%d - ", i + 1);

            for (int j = 0; j < NB_UE_PAR_SEMESTRE; j++) {
                UE ue_actuelle = etudiant[id_e].cursus_complet[i].no_ue[j];
                if (ue_actuelle.est_enregistree == 1) {
                    printf("%.1f (%s)", floorf(ue_actuelle.note * 10) / 10, ue_actuelle.RCUE);
                } else {
                    printf("* (*)");
                }
                if (j < NB_UE_PAR_SEMESTRE - 1) printf(" - ");
            }

            char *statut = etudiant[id_e].cursus_complet[i].statut;
            int est_pair = ((i + 1) % 2 == 0);
            int masque = est_pair && (strcmp(statut, "ajourne") == 0 || strcmp(statut, "diplome") == 0);

            if (!masque && strlen(statut) > 0) {
                printf(" - %s\n", statut);
            } else {
                printf(" -\n");
            }

            if (est_pair && strcmp(statut, "en cours") != 0 && strcmp(statut, "demission") != 0 && strcmp(statut, "defaillance") != 0) {
                afficher_ligne_bilan(&etudiant[id_e], i);
            }
        }
    }
    else {
        printf("Identifiant incorrect\n");
    }
}

/*
   Calcule la moyenne annuelle d'une UE et détermine son statut (ADM, AJ, AJB).
   Retourne 1 si ADM, -1 si AJB, 0 si AJ.*/
int attribution_rcue(const Etudiant *e, int sem_pair, int index_ue, float *moyenne) {
    float n1 = e->cursus_complet[sem_pair - 2].no_ue[index_ue].note;
    float n2 = e->cursus_complet[sem_pair - 1].no_ue[index_ue].note;
    *moyenne = (n1 + n2) / 2.0f;

    if (*moyenne >= 10.0f) return 1;
    else if (*moyenne < 8.0f) return -1;
    return 0;
}

/*
   Applique les codes ADC (Compensation dans la même année) et ADS (Validation à l'année suivante).*/
void attribution_compensations(Etudiant *e, int sem_pair, int index_ue) {
    UE *ue_impair = &e->cursus_complet[sem_pair - 2].no_ue[index_ue];
    UE *ue_pair   = &e->cursus_complet[sem_pair - 1].no_ue[index_ue];

    if (ue_impair->note < 10.0f) strcpy(ue_impair->RCUE, "ADC");
    else strcpy(ue_impair->RCUE, "ADM");

    if (ue_pair->note < 10.0f) strcpy(ue_pair->RCUE, "ADC");
    else strcpy(ue_pair->RCUE, "ADM");

    if (sem_pair > 2) {
        UE *ue_prec_1 = &e->cursus_complet[sem_pair - 4].no_ue[index_ue];
        UE *ue_prec_2 = &e->cursus_complet[sem_pair - 3].no_ue[index_ue];
        if (strncmp(ue_prec_1->RCUE, "AD", 2) != 0) strcpy(ue_prec_1->RCUE, "ADS");
        if (strncmp(ue_prec_2->RCUE, "AD", 2) != 0) strcpy(ue_prec_2->RCUE, "ADS");
    }
}

/*
   Gère le passage automatique des semestres impairs S1, S3 et S5.
   Marque aussi le semestre comme "passe" (pour le bilan).*/
void jury_impair(Etudiant *e) {
    int sem_idx = e->semestre_actuel - 1;
    for(int i=0; i<NB_UE_PAR_SEMESTRE; i++) {
        if (e->cursus_complet[sem_idx].no_ue[i].note >= 10.0f)
            strcpy(e->cursus_complet[sem_idx].no_ue[i].RCUE, "ADM");
        else
            strcpy(e->cursus_complet[sem_idx].no_ue[i].RCUE, "AJ");
    }
    strcpy(e->cursus_complet[sem_idx].statut, "");
    e->semestre_actuel++;

    if (e->semestre_actuel <= NB_SEMESTRES) {
        strcpy(e->cursus_complet[e->semestre_actuel - 1].statut, "en cours");
        for (int i = 0; i < NB_UE_PAR_SEMESTRE; i++) {
            e->cursus_complet[e->semestre_actuel - 1].no_ue[i].est_enregistree = 0;
        }
    }
}

/*
   Gère la validation des semestres S2, S4, S6 et donc en conséquent les années.
   Vérifie et gère les RCUE, les notes éliminatoires et les dettes des années passées.
   Décide aussi le passage, l'ajournement et le diplôme.*/
void jury_pair(Etudiant *e) {
    int sem_actuel = e->semestre_actuel;
    int rcue_valides = 0;
    int est_elimine = 0;

    for (int i = 0; i < NB_UE_PAR_SEMESTRE; i++) {
        float moyenne;
        int statut_rcue = attribution_rcue(e, sem_actuel, i, &moyenne);

        if (statut_rcue == 1) {
            rcue_valides++;
            attribution_compensations(e, sem_actuel, i);
        } else {
            UE *u1 = &e->cursus_complet[sem_actuel - 2].no_ue[i];
            UE *u2 = &e->cursus_complet[sem_actuel - 1].no_ue[i];
            strcpy(u1->RCUE, u1->note >= 10 ? "ADM" : "AJ");
            strcpy(u2->RCUE, u2->note >= 10 ? "ADM" : "AJ");
            if (statut_rcue == -1) est_elimine = 1;
        }
    }

    int passage_ok = 0;
    if (rcue_valides > (NB_UE_PAR_SEMESTRE / 2) && est_elimine == 0) {
        passage_ok = 1;
    }

    if (passage_ok && sem_actuel == 4) {
        for (int s = 0; s < 2; s++) {
            for (int u = 0; u < NB_UE_PAR_SEMESTRE; u++) {
                if (strncmp(e->cursus_complet[s].no_ue[u].RCUE, "AD", 2) != 0) passage_ok = 0;
            }
        }
    }

    if (passage_ok && sem_actuel == 6) {
        for (int s = 0; s < 6; s++) {
            for (int u = 0; u < NB_UE_PAR_SEMESTRE; u++) {
                if (strncmp(e->cursus_complet[s].no_ue[u].RCUE, "AD", 2) != 0) passage_ok = 0;
            }
        }
    }

    if (passage_ok) {
        if (sem_actuel < NB_SEMESTRES) {
            strcpy(e->cursus_complet[sem_actuel - 1].statut, "");
            e->semestre_actuel++;
            strcpy(e->cursus_complet[e->semestre_actuel - 1].statut, "en cours");
            for (int i = 0; i < NB_UE_PAR_SEMESTRE; i++)
                e->cursus_complet[e->semestre_actuel - 1].no_ue[i].est_enregistree = 0;
        } else {
            strcpy(e->cursus_complet[sem_actuel - 1].statut, "diplome");
        }
    } else {
        strcpy(e->cursus_complet[sem_actuel - 1].statut, "ajourne");
    }
}

/*
   Fonction globale qui gère et utilise les différents jurys.
   Vérifie les notes soient toutes présentes et appelle le jury pair ou impair.*/
void jury(Etudiant *e, int parite, int compteur_etudiant) {
    int etudiants_traites = 0;
    for (int i = 0; i < compteur_etudiant; ++i) {
        int sem = e[i].semestre_actuel;
        if (sem == parite && strcmp(e[i].cursus_complet[sem - 1].statut, "en cours") == 0) {

            int nb_notes = 0;
            for (int u = 0; u < NB_UE_PAR_SEMESTRE; ++u) {
                if (e[i].cursus_complet[sem - 1].no_ue[u].est_enregistree) nb_notes++;
            }

            if (nb_notes != NB_UE_PAR_SEMESTRE) {
                printf("Des notes sont manquantes\n");
                return;
            }

            if (sem % 2 != 0) {
                jury_impair(&e[i]);
            } else {
                jury_pair(&e[i]);
            }
            etudiants_traites++;
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", etudiants_traites);
}

/*
   Enregistre une défaillance
   et stoppe sa formation.*/
void defaillance(Etudiant etudiant[], int compteur) {
    int id;
    scanf("%i", &id);
    if (id >= 0 && id <= compteur) {
        int semestre = etudiant[id - 1].semestre_actuel;
        char *statut = etudiant[id - 1].cursus_complet[semestre - 1].statut;

        if (strcmp(statut, "ajourne") == 0 || strcmp(statut, "diplome") == 0 ||
            strcmp(statut, "") == 0 || etudiant[id - 1].est_defaillant == 1) {
             printf("Etudiant hors formation\n");
             return;
        }

        if (strcmp(statut, "en cours") == 0){
            etudiant[id - 1].est_defaillant = 1;
            printf("Defaillance enregistree\n");
            strcpy(etudiant[id - 1].cursus_complet[semestre - 1].statut, "defaillance");
        } else {
            printf("Etudiant hors formation\n");
        }
        return;
    }
    printf("Identifiant incorrect\n");
}

/*
   Enregistre une démission
   et stoppe sa formation. */
void demission(Etudiant etudiant[], int compteur) {
    int id;
    scanf("%i", &id);
    if (id >= 0 && id <= compteur) {
        int semestre = etudiant[id - 1].semestre_actuel;
        char *statut = etudiant[id - 1].cursus_complet[semestre - 1].statut;

        if (strcmp(statut, "ajourne") == 0 || strcmp(statut, "diplome") == 0 ||
            strcmp(statut, "") == 0 || etudiant[id - 1].demission == 1) {
             printf("Etudiant hors formation\n");
             return;
        }

        if (strcmp(statut, "en cours") == 0) {
            etudiant[id - 1].demission = 1;
            strcpy(etudiant[id - 1].cursus_complet[semestre - 1].statut, "demission");
            printf("Demission enregistree\n");
        } else {
            printf("Etudiant hors formation\n");
        }
        return;
    }
    printf("Identifiant incorrect\n");
}

/*
 Affiche les statistiques d'une année spécifique (1, 2 ou 3).
 Compte les démissions, défaillances, en cours, ajournés et passés.*/
void bilan(Etudiant etudiant[], int compteur) {
    int annee;
    scanf("%i", &annee);
    if (annee < 1 || annee > 3) {
        printf("Annee incorrecte\n");
        return;
    }

    int nb_demission = 0, nb_defaillance = 0, nb_encours = 0, nb_ajourne = 0, nb_passe = 0;
    int s_debut = (annee * 2) - 2;
    int s_fin = (annee * 2) - 1;
    int seuil_passage = annee * 2;

    for (int i = 0; i < compteur; i++) {
        if (etudiant[i].semestre_actuel > s_debut) {
            char *st1 = etudiant[i].cursus_complet[s_debut].statut;
            char *st2 = etudiant[i].cursus_complet[s_fin].statut;
            if (strcmp(st1, "demission") == 0 || strcmp(st2, "demission") == 0) {
                nb_demission++;
            } else if (strcmp(st1, "defaillance") == 0 || strcmp(st2, "defaillance") == 0) {
                nb_defaillance++;
            } else {
                if (strcmp(st2, "ajourne") == 0)
                    nb_ajourne++;
                else if (etudiant[i].semestre_actuel > seuil_passage || strcmp(st2, "diplome") == 0)
                    nb_passe++;
                else {
                    nb_encours++;
                }
            }
        }
    }
    printf("%d demission(s)\n", nb_demission);
    printf("%d defaillance(s)\n", nb_defaillance);
    printf("%d en cours\n", nb_encours);
    printf("%d ajourne(s)\n", nb_ajourne);
    printf("%d passe(s)\n", nb_passe);
}

int main() {
    Etudiant etudiant[MAX_ELEVES];
    char commande[20];
    int compteur_etudiant = 0;

    do {
        scanf("%s", commande);
        if (strcmp(commande, "INSCRIRE") == 0) {
            char prenom[TAILLE_MAX_ETU], nom[TAILLE_MAX_ETU];
            scanf("%50s %50s", prenom, nom);
            if (inscription(etudiant, prenom, nom, compteur_etudiant) == 1) compteur_etudiant++;
        }
        else if (strcmp(commande, "ETUDIANTS") == 0) {
            etudiants(etudiant, compteur_etudiant);
        }
        else if (strcmp(commande, "CURSUS") == 0) {
            cursus(etudiant, compteur_etudiant);
        }
        else if (strcmp(commande, "NOTE") == 0) {
            note(etudiant, compteur_etudiant);
        }
        else if (strcmp(commande, "JURY") == 0) {
            int num_semestre;
            scanf("%i", &num_semestre);
            if (num_semestre < 1 || num_semestre > 6) {
                printf("Semestre incorrect\n");
            } else {
                jury(etudiant, num_semestre, compteur_etudiant);
            }
        }
        else if (strcmp(commande, "DEFAILLANCE") == 0) {
            defaillance(etudiant, compteur_etudiant);
        }
        else if (strcmp(commande, "DEMISSION") == 0) {
            demission(etudiant, compteur_etudiant);
        }
        else if (strcmp(commande, "BILAN") == 0) {
            bilan(etudiant, compteur_etudiant);
        }
    } while (strcmp(commande, "EXIT") != 0);
}
