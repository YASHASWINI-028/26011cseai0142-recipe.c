#include <stdio.h>
#include <string.h>

struct Ingredient
{
    char name[35];
    char unit[15];
    float baseQty;
};

struct Recipe
{
    char recipeName[40];
    int baseServings;
    int ingredientCount;
    struct Ingredient items[15];
};

int main(void)
{
    struct Recipe r;
    int desiredServings;
    float scaleFactor;
    char searchName[35];
    int found = 0;

    printf("Enter recipe name: ");
    scanf(" %39[^\n]", r.recipeName);

    do
    {
        printf("Enter base servings: ");
        scanf("%d", &r.baseServings);
    } while (r.baseServings <= 0);

    do
    {
        printf("Enter number of ingredients (1-15): ");
        scanf("%d", &r.ingredientCount);
    } while (r.ingredientCount < 1 || r.ingredientCount > 15);

    /* Enter ingredient details */
    for (int i = 0; i < r.ingredientCount; i++)
    {
        printf("\nEnter ingredient %d name: ", i + 1);
        scanf(" %34[^\n]", r.items[i].name);

        printf("Enter unit: ");
        scanf(" %14s", r.items[i].unit);

        do
        {
            printf("Enter quantity: ");
            scanf("%f", &r.items[i].baseQty);
        } while (r.items[i].baseQty <= 0);
    }

    /* Get desired servings and calculate scaled quantities */
    do
    {
        printf("\nEnter desired servings: ");
        scanf("%d", &desiredServings);
    } while (desiredServings <= 0);

    scaleFactor = (float)desiredServings / r.baseServings;

    printf("\n--- Scaled Recipe ---\n");
    printf("Recipe: %s\n", r.recipeName);
    printf("Servings: %d\n", desiredServings);

    for (int i = 0; i < r.ingredientCount; i++)
    {
        printf("%s: %.2f %s\n",
               r.items[i].name,
               r.items[i].baseQty * scaleFactor,
               r.items[i].unit);
    }

    /* Search for an ingredient by name */
    printf("\nEnter ingredient name to search: ");
    scanf(" %34[^\n]", searchName);

    for (int i = 0; i < r.ingredientCount; i++)
    {
        if (strcmp(r.items[i].name, searchName) == 0)
        {
            printf("\nIngredient found!\n");
            printf("Name: %s\n", r.items[i].name);
            printf("Original Quantity: %.2f %s\n",
                   r.items[i].baseQty,
                   r.items[i].unit);
            printf("Scaled Quantity: %.2f %s\n",
                   r.items[i].baseQty * scaleFactor,
                   r.items[i].unit);

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nIngredient not found!\n");
    }

    return 0;
}
