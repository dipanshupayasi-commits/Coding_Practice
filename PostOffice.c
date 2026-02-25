#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#define MAX_STRING_LENGTH 6

struct package
{
    char* id;
    int weight;
};

typedef struct package package;

struct post_office
{
    int min_weight;
    int max_weight;
    package* packages;
    int packages_count;
};

typedef struct post_office post_office;

struct town
{
    char* name;
    post_office* offices;
    int offices_count;
};

typedef struct town town;



void print_all_packages(town t) {
    printf("%s:\n", t.name);
    for (int i = 0; i < t.offices_count; i++)
    {
        printf("\t%d:\n", i);
        for (int j = 0; j < t.offices[i].packages_count; j++)
        {
            printf("\t\t%s\n", t.offices[i].packages[j].id);
        }
    }
}

void send_all_acceptable_packages(town* source, int source_office_index, town* target, int target_office_index) {
    int numtargetPkg = 0;
    int numSrcPkg = 0;
    int totalNumPkg = 0;
    package *tempTargetPkg, *tempSrcPkg;
    int i;

    totalNumPkg = source->offices[source_office_index].packages_count + target->offices[target_office_index].packages_count;
    tempTargetPkg = malloc(totalNumPkg * sizeof(package));
    tempSrcPkg = malloc(source->offices[source_office_index].packages_count * sizeof(package));

    for (i = 0; i < target->offices[target_office_index].packages_count; i++)
    {
        tempTargetPkg[numtargetPkg++] = target->offices[target_office_index].packages[i];
    }

    for (i = 0; i < source->offices[source_office_index].packages_count; i++)
    {
        if ((source->offices[source_office_index].packages[i].weight >= target->offices[target_office_index].min_weight) &&
            (source->offices[source_office_index].packages[i].weight <= target->offices[target_office_index].max_weight))
        {
            tempTargetPkg[numtargetPkg++] = source->offices[source_office_index].packages[i];
            source->offices[source_office_index].packages_count++;
            source->offices[source_office_index].packages = realloc(source->offices[source_office_index].packages, )
        }
        else
        {
            //printf("DEBUG-Src:\t %s %d\n", source->offices[source_office_index].packages[i].id, source->offices[source_office_index].packages[i].weight);
            tempSrcPkg[numSrcPkg++] = source->offices[source_office_index].packages[i];
        }
    }

    free(source->offices[source_office_index].packages);
    free(target->offices[target_office_index].packages);

    source->offices[source_office_index].packages = malloc((numSrcPkg +1)* sizeof(package));
    target->offices[target_office_index].packages = malloc((numtargetPkg + 1) * sizeof(package));

    for (i = 0; i < numSrcPkg; i++)
    {
        source->offices[source_office_index].packages[i].id = tempSrcPkg[i].id;
        source->offices[source_office_index].packages[i].weight = tempSrcPkg[i].weight;
    }
    source->offices[source_office_index].packages_count = numSrcPkg;

    for (i = 0; i < numtargetPkg; i++)
    {
        target->offices[target_office_index].packages[i].id = tempTargetPkg[i].id;
        target->offices[target_office_index].packages[i].weight = tempTargetPkg[i].weight;
    }
    target->offices[target_office_index].packages_count = numtargetPkg;

    free(tempSrcPkg);
    free(tempTargetPkg);
}

town town_with_most_packages(town* towns, int towns_count) {
    int *numOfpackage = calloc(towns_count, sizeof(int));
    int maxPackageIdx = 0, maxPckageCount = 0;
    int i;

    for ( i = 0; i < towns_count; i++)
    {
        for (int j = 0; j < towns[i].offices_count; j++)
        {
            numOfpackage[i] += towns[i].offices[j].packages_count;
        }
    }

    for (i = 0;i<towns_count;i++)
    {
        if (maxPckageCount < numOfpackage[i])
        {
            maxPckageCount = numOfpackage[i];
            maxPackageIdx = i;
        }
    }
    return towns[maxPackageIdx];
}


town* find_town(town* towns, int towns_count, char* name) {
    int i;
    for (i = 0; i < towns_count; i++)
    {
        if (!strcmp(towns[i].name, name))
        {
            break;
        }
    }
    return &towns[i];
}

int main()
{
    int towns_count;
    scanf("%d", &towns_count);
    town* towns = malloc(sizeof(town)*towns_count);
    for (int i = 0; i < towns_count; i++) {
        towns[i].name = malloc(sizeof(char) * MAX_STRING_LENGTH);
        scanf("%s", towns[i].name);
        scanf("%d", &towns[i].offices_count);
        towns[i].offices = malloc(sizeof(post_office)*towns[i].offices_count);
        for (int j = 0; j < towns[i].offices_count; j++) {
            scanf("%d%d%d", &towns[i].offices[j].packages_count, &towns[i].offices[j].min_weight, &towns[i].offices[j].max_weight);
            towns[i].offices[j].packages = malloc(sizeof(package)*towns[i].offices[j].packages_count);
            for (int k = 0; k < towns[i].offices[j].packages_count; k++) {
                towns[i].offices[j].packages[k].id = malloc(sizeof(char) * MAX_STRING_LENGTH);
                scanf("%s", towns[i].offices[j].packages[k].id);
                scanf("%d", &towns[i].offices[j].packages[k].weight);
            }
        }
    }
    int queries;
    scanf("%d", &queries);
    char town_name[MAX_STRING_LENGTH];
    while (queries--) {
        int type;
        scanf("%d", &type);
        switch (type) {
        case 1:
            scanf("%s", town_name);
            town* t = find_town(towns, towns_count, town_name);
            print_all_packages(*t);
            break;
        case 2:
            scanf("%s", town_name);
            town* source = find_town(towns, towns_count, town_name);
            int source_index;
            scanf("%d", &source_index);
            scanf("%s", town_name);
            town* target = find_town(towns, towns_count, town_name);
            int target_index;
            scanf("%d", &target_index);
            send_all_acceptable_packages(source, source_index, target, target_index);
            break;
        case 3:
            printf("Town with the most number of packages is %s\n", town_with_most_packages(towns, towns_count).name);
            break;
        }
    }
    return 0;
}