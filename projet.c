
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <time.h>

/* Chaque drone a un identifiant et trois coordonnées dans l'espace. */
struct Drone {
    int   id;
    float x;
    float y;
    float z;
};

/* On stocke ici les deux drones les plus proches et leur distance. */
typedef struct {
    int   id_a;
    int   id_b;
    float distance;
} PaireProche;


static inline struct Drone *drone_at(struct Drone *base, int i)
{
    return (base + i);
}

static inline float dist_carre(const struct Drone *a, const struct Drone *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx*dx + dy*dy + dz*dz;
}

/* On échange deux drones en mémoire. Le QuickSort en a besoin pour trier. */
static void echanger(struct Drone *a, struct Drone *b)
{
    struct Drone tmp = *a;
    *a = *b;
    *b = tmp;
}

/* On choisit le dernier élément comme pivot.
   Tous les drones avec un X plus petit vont à gauche du pivot
   et tous ceux avec un X plus grand vont à droite. */
static int partition(struct Drone *base, int lo, int hi)
{
    float pivot_x = drone_at(base, hi)->x;
    int i = lo - 1;
    int j;

    for (j = lo; j < hi; j++) {
        if (drone_at(base, j)->x <= pivot_x) {
            i++;
            echanger(drone_at(base, i), drone_at(base, j));
        }
    }
    echanger(drone_at(base, i + 1), drone_at(base, hi));
    return i + 1;
}

/* On trie tous les drones par coordonnée X croissante.
   Après ce tri les drones proches en X sont aussi proches dans le tableau.
   Complexité moyenne O(n log n). */
static void quicksort_x(struct Drone *base, int lo, int hi)
{
    if (lo < hi) {
        int p = partition(base, lo, hi);
        quicksort_x(base, lo, p - 1);
        quicksort_x(base, p + 1, hi);
    }
}

/* On parcourt le tableau trié avec un pointeur i.
   Pour chaque drone i on regarde les drones à sa gauche.
   Si l'écart sur X dépasse min_dist on s'arrête car la distance
   3D sera forcément plus grande que ce qu'on a déjà trouvé.
   Sinon on calcule la vraie distance et on met à jour si c'est mieux. */
PaireProche trouver_paire_proche(struct Drone *essaim, int n)
{
    PaireProche resultat;
    resultat.id_a     = -1;
    resultat.id_b     = -1;
    resultat.distance = FLT_MAX;

    if (n < 2) return resultat;

    quicksort_x(essaim, 0, n - 1);

    float min_dist_carre = FLT_MAX;
    int   gauche = 0;
    int   i, j;

    for (i = 1; i < n; i++) {

        struct Drone *di = drone_at(essaim, i);

        /* On avance le bord gauche de la fenêtre.
           Si l'écart X est trop grand ce drone ne peut plus aider. */
        float min_dist = sqrtf(min_dist_carre);
        while (gauche < i &&
               di->x - drone_at(essaim, gauche)->x > min_dist)
        {
            gauche++;
        }

        /* On compare drone i avec tous les drones encore dans la fenêtre. */
        for (j = gauche; j < i; j++) {

            struct Drone *dj = drone_at(essaim, j);
            float dc = dist_carre(di, dj);

            /* Si on trouve une paire plus proche on mémorise les deux drones. */
            if (dc < min_dist_carre) {
                min_dist_carre = dc;
                resultat.id_a  = dj->id;
                resultat.id_b  = di->id;
            }
        }
    }

    /* On appelle sqrt une seule fois sur le résultat final. */
    resultat.distance = sqrtf(min_dist_carre);
    return resultat;
}

/* On remplit chaque drone avec un identifiant et des coordonnées aléatoires
   dans un espace de 1000 mètres de côté. */
static void generer_essaim(struct Drone *essaim, int n)
{
    int i;
    srand((unsigned)time(NULL));

    for (i = 0; i < n; i++) {
        struct Drone *d = drone_at(essaim, i);
        d->id = i;
        d->x  = (float)(rand() % 100000) / 100.0f;
        d->y  = (float)(rand() % 100000) / 100.0f;
        d->z  = (float)(rand() % 100000) / 100.0f;
    }
}

int main(void)
{
    const int N = 10000;

    /* On alloue un seul bloc mémoire continu pour les 10 000 drones. */
    struct Drone *essaim = (struct Drone *)malloc(N * sizeof(struct Drone));
    if (essaim == NULL) {
        fprintf(stderr, "Erreur : malloc a echoue.\n");
        return EXIT_FAILURE;
    }

    generer_essaim(essaim, N);

    clock_t debut = clock();
    PaireProche paire = trouver_paire_proche(essaim, N);
    clock_t fin = clock();

    double temps_ms = 1000.0 * (double)(fin - debut) / CLOCKS_PER_SEC;

    printf("Paire la plus proche : Drone #%d  <-->  Drone #%d\n",
           paire.id_a, paire.id_b);
    printf("Distance             : %.4f metres\n", paire.distance);
    printf("Temps d'execution    : %.3f ms\n", temps_ms);
    printf("Contrainte 1 ms      : %s\n",
           temps_ms <= 1.0 ? "RESPECTEE" : "DEPASSEE");

    /* On libère la mémoire et on met le pointeur à NULL. */
    free(essaim);
    essaim = NULL;

    return EXIT_SUCCESS;
}