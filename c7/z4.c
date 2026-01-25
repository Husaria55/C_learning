/*Napisz program wypisujący wszystkie liście drzewa posortowane alfabetycznie oddzielone przecinkami. Program jako dane wejściowe przyjmuje nazwę korzenia, np. 'A1'. Poniższa notacja nawiązuje do plików .dot. Plik zawierający opis drzewa ma następującą budową:
liczba węzłów drzewa,
ciąg trójek: dziecko1,dziecko2→rodzic;


Przykład pliku i drzewo:
dbin.txt:
7
B1,B2->A1;
Q21,P22->B1;
Y3,K33->B2;
C1,D2->Y3;
G1,K7->K33;
L21,N3->G1;
M22,P9->N3;
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_LEAVES 1000

typedef struct
{
    char name[MAX_NAME_LEN];
    int left_idx;
    int right_idx;
} Node;

Node *nodes = NULL;
int nodes_count = 0;
int nodes_capacity = 0;

char *leaves[MAX_LEAVES];
int leaves_count = 0;

int find_or_add_node(const char *name)
{
    for (int i = 0; i < nodes_count; i++)
    {
        if (strcmp(nodes[i].name, name) == 0)
        {
            return i;
        }
    }

    if (nodes_count >= nodes_capacity)
    {
        nodes_capacity *= 2;
        nodes = realloc(nodes, nodes_capacity * sizeof(Node));
        if (!nodes)
        {
            perror("Blad alokacji pamieci");
            exit(1);
        }
    }

    int idx = nodes_count;
    strcpy(nodes[idx].name, name);
    nodes[idx].left_idx = -1;
    nodes[idx].right_idx = -1;
    nodes_count++;

    return idx;
}

void find_leaves_recursive(int current_idx)
{
    if (current_idx == -1)
        return;

    int left = nodes[current_idx].left_idx;
    int right = nodes[current_idx].right_idx;

    if (left == -1 && right == -1)
    {
        leaves[leaves_count] = strdup(nodes[current_idx].name);
        leaves_count++;
    }
    else
    {
        if (left != -1)
            find_leaves_recursive(left);
        if (right != -1)
            find_leaves_recursive(right);
    }
}

int compare_strings(const void *a, const void *b)
{
    return strcmp(*(const char **)a, *(const char **)b);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "uzycie %s ,nazwa_korzenia>\n", argv[0]);
        return 1;
    }

    char *root_name = argv[1];
    FILE *file = fopen("dbin.txt", "r");

    if (!file)
    {
        perror("Nie mozna otworzyc pliku");
        return 1;
    }

    int n_declared;
    if (fscanf(file, "%d", &n_declared) != 1)
    {
        fprintf(stderr, "blad formatu pliku");
        fclose(file);
        return 1;
    }

    nodes_capacity = (n_declared > 5) ? n_declared * 3 : 20;
    nodes = malloc(nodes_capacity * sizeof(Node));
    if (!nodes)
        return 1;

    char child1[MAX_NAME_LEN], child2[MAX_NAME_LEN], parent[MAX_NAME_LEN];

    while (fscanf(file, " %[^,],%[^-]->%[^;];", child1, child2, parent) == 3)
    {
        int p_idx = find_or_add_node(parent);
        int c1_idx = find_or_add_node(child1);
        int c2_idx = find_or_add_node(child2);

        nodes[p_idx].left_idx = c1_idx;
        nodes[p_idx].right_idx = c2_idx;
    }
    fclose(file);

    int start_node_idx = -1;
    for (int i = 0; i < nodes_count; i++)
    {
        if (strcmp(nodes[i].name, root_name) == 0)
        {
            start_node_idx = i;
            break;
        }
    }

    if (start_node_idx == -1)
    {
        printf("Podany korzen '%s' nie istnieje w wczytanym drzewie \n", root_name);
        free(nodes);
        return 0;
    }

    find_leaves_recursive(start_node_idx);

    qsort(leaves, leaves_count, sizeof(char *), compare_strings);

    for (int i = 0; i < leaves_count; i++)
    {
        printf("%s", leaves[i]);
        if (i < leaves_count - 1)
        {
            printf(", ");
        }
        free(leaves[i]);
    }
    printf("\n");
    free(nodes);
    return 0;
}
