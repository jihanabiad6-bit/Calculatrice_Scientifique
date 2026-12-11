/*
 * ============================================================
 *  Calculatrice Scientifique - C / API Windows (Win32)
 *  Auteure : Jihan Abiad - ESTT Tétouan
 *
 *  Compilation (MinGW-w64) :
 *      gcc calculatrice.c -o calculatrice.exe -lm -mwindows
 * ============================================================
 */

/* ---------- Bibliothèques ---------- */
#include <windows.h>   /* API Windows : fenêtres, boutons, messages */
#include <stdio.h>     /* sscanf, sprintf */
#include <string.h>    /* strcpy, strcat, strlen, strcmp, memmove */
#include <math.h>      /* sin, cos, tan, sqrt, pow, exp, fabs, fmod */
#include <stdlib.h>    /* strtod (conversion texte -> nombre) */

/* ---------- Constantes ---------- */
#define MAX_EXPR 512   /* taille maximale d'une expression saisie */
#define MAX_HIST 50    /* nombre maximal d'entrées dans l'historique */
#define PI 3.14159265358979323846  /* valeur de pi (pour convertir degrés -> radians) */

/* ---------- Variables globales ---------- */
HWND hDisp, hHist;                 /* handles : zone d'affichage et liste d'historique */
char expr[MAX_EXPR] = "";          /* expression en cours de saisie */
char history[MAX_HIST][MAX_EXPR];  /* tableau qui stocke l'historique */
int histCount = 0;                 /* nombre d'entrées actuellement dans l'historique */

/* ------------------------------------------------------------
 * updateDisplay : affiche l'expression courante dans la zone
 * de texte en haut de la fenêtre.
 * ------------------------------------------------------------ */
void updateDisplay() {
    SetWindowText(hDisp, expr);
}

/* ------------------------------------------------------------
 * addToHistory : ajoute un calcul (ex. "2+3 = 5.00000") à
 * l'historique, en mémoire et dans la liste visible.
 * ------------------------------------------------------------ */
void addToHistory(const char* entry) {
    if (histCount < MAX_HIST) {
        /* Il reste de la place : on ajoute à la fin */
        strcpy(history[histCount++], entry);
    } else {
        /* Historique plein : on décale tout d'une case vers le haut
           (la plus ancienne entrée est supprimée) puis on ajoute la nouvelle */
        memmove(history[0], history[1], sizeof(char) * (MAX_HIST - 1) * MAX_EXPR);
        strcpy(history[MAX_HIST - 1], entry);
    }
    /* Ajoute aussi la ligne dans la ListBox affichée à l'écran */
    SendMessage(hHist, LB_ADDSTRING, 0, (LPARAM)entry);
}

/* ------------------------------------------------------------
 * clearHistory : vide l'historique (mémoire + affichage).
 * ------------------------------------------------------------ */
void clearHistory() {
    histCount = 0;                                  /* remet le compteur à zéro */
    SendMessage(hHist, LB_RESETCONTENT, 0, 0);      /* vide la ListBox */
}

/* ------------------------------------------------------------
 * evalExpr : calcule le résultat d'une expression texte.
 *  - Cas 1 : fonction scientifique seule, ex. "sin(30)"
 *  - Cas 2 : suite d'opérations, ex. "2+3*4" (de gauche à droite,
 *            sans priorité des opérateurs)
 * ------------------------------------------------------------ */
double evalExpr(char* e) {
    double res, a, b;   /* res : résultat ; a, b : paramètres des fonctions */
    char* next;         /* pointeur qui avance dans la chaîne pendant l'analyse */

    /* --- Fonctions scientifiques ---
       sscanf renvoie le nombre de valeurs lues : si le format correspond,
       on calcule directement et on quitte la fonction. */
    if (sscanf(e, "sin(%lf)", &a) == 1)   return sin(a * PI / 180.0);  /* sinus (degrés) */
    if (sscanf(e, "cos(%lf)", &a) == 1)   return cos(a * PI / 180.0);  /* cosinus (degrés) */
    if (sscanf(e, "tan(%lf)", &a) == 1)   return tan(a * PI / 180.0);  /* tangente (degrés) */
    if (sscanf(e, "sqrt(%lf)", &a) == 1)  return sqrt(a);              /* racine carrée */
    if (sscanf(e, "nrt(%lf,%lf)", &a, &b) == 2) return pow(b, 1.0 / a);/* racine n-ième : nrt(n,x) */
    if (sscanf(e, "abs(%lf)", &a) == 1)   return fabs(a);              /* valeur absolue */
    if (sscanf(e, "exp(%lf)", &a) == 1)   return exp(a);               /* exponentielle e^x */

    /* --- Calcul avec opérateurs ---
       On lit d'abord le premier nombre ; strtod place 'next' juste après. */
    res = strtod(e, &next);

    /* Tant qu'il reste des caractères dans la chaîne */
    while (*next != '\0') {
        char op = *next;                       /* opérateur lu (+, -, *, /, ^, %) */
        next++;                                /* on passe au caractère suivant */
        double nextVal = strtod(next, &next);  /* on lit le nombre qui suit l'opérateur */

        if (op == '+')      res += nextVal;                                  /* addition */
        else if (op == '-') res -= nextVal;                                  /* soustraction */
        else if (op == '*') res *= nextVal;                                  /* multiplication */
        else if (op == '/') res = (nextVal != 0) ? res / nextVal : 0;        /* division (0 si division par 0) */
        else if (op == '^') res = pow(res, nextVal);                         /* puissance */
        else if (op == '%') res = fmod(res, nextVal);                        /* modulo */
        else break;                                                          /* opérateur inconnu : on arrête */
    }
    return res;   /* résultat final */
}

/* ------------------------------------------------------------
 * handleButton : réagit au clic sur un bouton selon son texte.
 * ------------------------------------------------------------ */
void handleButton(const char* txt) {

    /* Bouton "C" : efface toute l'expression */
    if (!strcmp(txt, "C")) {
        strcpy(expr, "");
        updateDisplay();
    }
    /* Bouton "<x|" : supprime le dernier caractère (retour arrière) */
    else if (!strcmp(txt, "<x|")) {
        int l = strlen(expr);
        if (l > 0) {
            expr[l - 1] = '\0';   /* on raccourcit la chaîne d'un caractère */
            updateDisplay();
        }
    }
    /* Bouton "CLS" : vide l'historique */
    else if (!strcmp(txt, "CLS")) {
        clearHistory();
    }
    /* Bouton "PI" : insère la valeur de pi dans l'expression */
    else if (!strcmp(txt, "PI")) {
        strcat(expr, "3.14159265358979");
        updateDisplay();
    }
    /* Bouton "=" : calcule et affiche le résultat */
    else if (!strcmp(txt, "=")) {
        if (strlen(expr) == 0) return;      /* rien à calculer */

        char saved[MAX_EXPR];
        strcpy(saved, expr);                /* on garde l'expression pour l'historique */

        double res = evalExpr(expr);        /* calcul du résultat */

        char entry[MAX_EXPR * 2];
        sprintf(entry, "%s = %.5lf", saved, res);  /* ex. "2+3 = 5.00000" */
        addToHistory(entry);                /* ajout à l'historique */

        sprintf(expr, "%.5lf", res);        /* le résultat devient la nouvelle expression */
        updateDisplay();
    }
    /* Tous les autres boutons (chiffres, opérateurs, fonctions...) :
       on ajoute simplement leur texte à l'expression */
    else {
        if (strlen(expr) < MAX_EXPR - 10)   /* protection contre le dépassement de tampon */
            strcat(expr, txt);
        updateDisplay();
    }
}

/* ------------------------------------------------------------
 * WndProc : procédure de la fenêtre. Windows l'appelle à chaque
 * événement (création, clic, fermeture...).
 * ------------------------------------------------------------ */
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    /* ----- Création de la fenêtre : on construit l'interface ----- */
    case WM_CREATE: {
        /* Zone d'affichage (champ de texte aligné à droite) */
        hDisp = CreateWindow("EDIT", "",
                             WS_VISIBLE | WS_CHILD | WS_BORDER | ES_RIGHT,
                             10, 10, 560, 30,           /* x, y, largeur, hauteur */
                             hwnd, NULL, NULL, NULL);

        /* Liste de l'historique (à droite des boutons, avec barre de défilement) */
        hHist = CreateWindow("LISTBOX", NULL,
                             WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOTIFY,
                             310, 60, 260, 350,
                             hwnd, (HMENU)200, NULL, NULL);

        /* Texte de chaque bouton, de gauche à droite et de haut en bas */
        char* btns[] = {
            "7", "8", "9", "/", "sin(",
            "4", "5", "6", "*", "cos(",
            "1", "2", "3", "-", "tan(",
            "0", ".", "^", "+", "sqrt(",
            "PI", "abs(", "exp(", "nrt(", "CLS",
            "%", "(", ")", ",", "<x|",
            "C", "="
        };

        /* Paramètres de la grille de boutons */
        int total = 32;   /* nombre de boutons */
        int cols = 5;     /* nombre de colonnes */
        int bw = 56;      /* largeur d'un bouton */
        int bh = 40;      /* hauteur d'un bouton */
        int sx = 10;      /* position x de départ */
        int sy = 60;      /* position y de départ */

        for (int i = 0; i < total; i++) {
            int c = i % cols;   /* colonne du bouton */
            int r = i / cols;   /* ligne du bouton */

            /* Le bouton "=" est deux fois plus large que les autres */
            int w = (!strcmp(btns[i], "=")) ? bw * 2 + 5 : bw;

            /* Création du bouton à sa position dans la grille */
            CreateWindow("BUTTON", btns[i],
                         WS_VISIBLE | WS_CHILD,
                         sx + c * (bw + 5), sy + r * (bh + 5), w, bh,
                         hwnd, (HMENU)(i + 1), NULL, NULL);

            if (!strcmp(btns[i], "=")) break;   /* "=" est le dernier bouton */
        }
        break;
    }

    /* ----- Clic sur un contrôle (bouton) ----- */
    case WM_COMMAND:
        if (HIWORD(wParam) == BN_CLICKED) {
            char txt[32];
            GetWindowText((HWND)lParam, txt, 32);   /* récupère le texte du bouton cliqué */
            handleButton(txt);                      /* exécute l'action correspondante */
        }
        break;

    /* ----- Fermeture de la fenêtre : on arrête le programme ----- */
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    /* Traitement par défaut de Windows pour les autres messages */
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

/* ------------------------------------------------------------
 * main : point d'entrée du programme.
 * ------------------------------------------------------------ */
int main() {
    /* Définition de la classe de fenêtre */
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;                       /* fonction qui gère les événements */
    wc.lpszClassName = "CalcPro";                   /* nom de la classe */
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);  /* couleur de fond standard */
    RegisterClass(&wc);                             /* enregistrement auprès de Windows */

    /* Création de la fenêtre principale */
    CreateWindow("CalcPro", "Calculatrice Scientifique",
                 WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                 100, 100, 600, 460,                /* x, y, largeur, hauteur */
                 NULL, NULL, NULL, NULL);

    /* Boucle de messages : tourne jusqu'à la fermeture de la fenêtre */
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);   /* traduit les messages clavier */
        DispatchMessage(&msg);    /* envoie le message à WndProc */
    }
    return 0;
}
