#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> //include all needed things


void showInventory(int *itemCount, char inventory[][30], int *hp, int *def, int *atk);
void battle(char enemy[], int reward, int amount, int *hp, int *def, int *atk, int *coin, int *itemCount, char inventory[][30]);
void showShop(int *coin, char inventory[][30], int *itemCount, int *hp, int *def, int *atk);
void showCharacter(char name[], int hp, int def, int coin, int atk);

void showInventory(int *itemCount, char inventory[][30], int *hp, int *def, int *atk) {//function for inventory
    int item;
    char choice;
    
    if(*itemCount==0){
        printf("Your inventory is empty\n");
        return;
    }

    printf("\nInventory:\n");

    for (int i = 0; i < *itemCount; i++) {
        printf("%d) %s\n", i + 1, inventory[i]);//shows inventory
    }

    while (1) {
        printf("\nDo you want to use something here? (Y/N): ");//actions for inventory
        scanf(" %c", &choice);

        if (choice == 'Y' || choice == 'y') {
            break;
        }
        else if (choice == 'N' || choice == 'n') {
            return;
        }
        else {
            printf("Please enter Y or N.\n");
        }
    }

    while (1) {
        printf("Type inventory number of the item: ");//user wants to use something
        scanf("%d", &item);
        if (item >= 1 && item <= *itemCount) {
            break;
        }else{
            printf("Invalid item number.\n");
        }
        
    }

    if (strcmp(inventory[item - 1], "Potion") == 0) {//user chose potion

        if (*hp + 10 > 100)
            (*hp) = 100;
        else
            (*hp) += 10;

        printf("You used a Potion! HP is now %d.\n", *hp);
        inventory[item - 1][0]='\0';
        (*itemCount)--;
        for(int i=item-1;i<9;i++){
            strcpy(inventory[i],inventory[i+1]);
        }
        inventory[9][0]='\0';

    }
    else if (strcmp(inventory[item - 1], "Bandage") == 0) {//user chose bandage
        (*def)+= 10;
        printf("You used a Bandage! DEF is now %d.\n", *def);
        inventory[item - 1][0]='\0';
        (*itemCount)--;
        for(int i=item-1;i<9;i++){
            strcpy(inventory[i],inventory[i+1]);
        }
        inventory[9][0]='\0';
    }
    else if (strcmp(inventory[item - 1], "Stick") == 0) {
        (*atk)=10;
        printf("You used a Stick! ATK is now %d.\n", *atk);
        inventory[item - 1][0]='\0';
        (*itemCount)--;
        for(int i=item-1;i<9;i++){
            strcpy(inventory[i],inventory[i+1]);
        }
        inventory[9][0]='\0';
    }else if(strcmp(inventory[item - 1], "Sword") == 0){
        (*atk)=15;
        printf("You used a Sword! ATK is now %d.\n", *atk);
        inventory[item - 1][0]='\0';
        (*itemCount)--;
        for(int i=item-1;i<9;i++){
            strcpy(inventory[i],inventory[i+1]);
        }
        inventory[9][0]='\0';
    }
}


void battle(char enemy[],int reward,int amount, int *hp, int *def, int *atk, int *coin, int *itemCount,char inventory[][30]){//function for battles
    int enemyATK=0;
    int enemyHP=0;
    int option;
    if(strcmp(enemy, "Goblin")==0 || strcmp(enemy, "Zombie")==0){
            enemyATK=5;
            enemyHP=20;
        }else if(strcmp(enemy, "Skeleton")==0 || strcmp(enemy, "Wolf")==0){
            enemyATK=10;
            enemyHP=35;
        }

        for(int i = 1; i <= amount; i++){
            printf("\nYou can use inventory before battle by typing 1: ");
            scanf("%d",&option);
            if(option==1){
                showInventory(itemCount,inventory,hp,def,atk);
            }else{
                printf("\nOkay :(");
            }
            printf("\n~~Enemy %d: %s appears!~~\n", i, enemy);
            int currentHP = enemyHP;
            while(currentHP > 0){
            printf("%sEnemy HP: %d\n", enemy, currentHP);
            printf("Your HP: %d\n", *hp);
            int choice;
            printf("1) Attack\n2) Double attack(-5 HP)\n");
            scanf("%d", &choice);
            if(choice == 1){
                currentHP -= *atk;
            } else if(choice == 2){
                currentHP -= 2 * (*atk);
                (*hp)-=5;
                if(*hp<=0){
                    printf("You died :(\n You can try again later");
                    exit(0);
                }
            }else{
                printf("You were attacked suddenly\n");
            }
            int damage = enemyATK - *def;
            if(damage < 0) damage = 0;
            (*hp) -= damage;
            if(*hp<=0){
                printf("You died :(\n You can try again later");
                exit(0);
            }
        }
    }
}



void showShop(int *coin, char inventory[][30],int *itemCount, int *hp,int *def, int*atk){//function for shop
    int option;
    printf("Hello! Choose your item.\n");
    printf("COINS: %d\n",*coin);
    printf("1) Sword (ATK 15): 20 coin\n");
    printf("2) Potion (HP +10): 5 coin\n");
    printf("3) Bandage (DEF +10): 5 coin\n");
    scanf("%d",&option);
    if((*itemCount)==10){
        printf("Remove something before buying\n");
        showInventory(itemCount,inventory,hp,def,atk);
        return;
    }
    if(option==1){
        if((*coin)>=20){
            for(int i=0;i<10;i++){
                if (strcmp(inventory[i], "") == 0){
                    strcpy(inventory[i], "Sword");
                    (*itemCount)++;
                    (*coin)-=20;
                    break;
                }
            }
        }else{
            printf("Not enough money\n");
        }
    }else if(option==2){
        if((*coin)>=5){
            for(int i=0;i<10;i++){
                if (strcmp(inventory[i], "") == 0){
                    strcpy(inventory[i], "Potion");
                    (*itemCount)++;
                    (*coin)-=5;
                    break;
                }
            }
        }
    }else if(option==3){
        if((*coin)>=5){
            for(int i=0;i<10;i++){
                if (strcmp(inventory[i], "") == 0){
                    strcpy(inventory[i], "Bandage");
                    (*itemCount)++;
                    (*coin)-=5;
                    break;
                }
            }
        }

    }else{
        printf("You did not buy anything");
    }

}


void showCharacter(char name[], int hp, int def, int coin, int atk) {//stats
    printf("\nNAME: %s\nHP: %d\nDEF: %d\nATK: %d\nCOINS: %d", name, hp, def, atk, coin);
}


int main() {//game itself
    int coin=0;
    int hp = 100;
    int def = 0;
    int atk=5;
    int choice1;
    int itemCount = 0;
    int options=0;
    char name[50] = "John";
    char choice2;
    char inventory[10][30] = {""};//all needed variables
//Tutorial
    printf("Hello! Choose your start item.\n");
    printf("1) Stick (ATK 10)\n");
    printf("2) Potion (HP +10)\n");
    printf("3) Bandage (DEF +10)\n");

    scanf("%d", &choice1);

    while (1) {//First item event

        if (choice1 == 1) {
            strcpy(inventory[0], "Stick");
            break;
        }
        else if (choice1 == 2) {
            strcpy(inventory[0], "Potion");
            break;
        }
        else if (choice1 == 3) {
            strcpy(inventory[0], "Bandage");
            break;
        }
        else {
            printf("Choose a valid option: ");
            scanf("%d", &choice1);
        }
    }

    itemCount++;

    printf("\nYou can check your inventory by typing 1.\n");//inventory event
    scanf("%d", &options);

    while (options != 1) {
        printf("Type 1 to show inventory: ");
        scanf("%d", &options);
    }

    showInventory(&itemCount, inventory, &hp, &def, &atk);

    printf("\nGood job! Now let's look at character characteristics by typing 2.\n");//stats event
    scanf("%d", &options);

    while (options != 2) {
        printf("Type 2 to show characteristics: ");
        scanf("%d", &options);
    }

    showCharacter(name, hp, def,coin, atk);

    printf("\nDo you want to change your name? (Y/N): ");
    scanf(" %c", &choice2);

    if (choice2 == 'Y' || choice2 == 'y') {//name event
        printf("Enter your new name: ");
        scanf("%49s", name);
        printf("\nLet's look at your character now:\n");//new name event
        showCharacter(name, hp, def,coin,atk);
    }
    else {
        printf("Whatever...\n");
    }

    printf("\nLet's start now\n");
    int running=1;

    while(running){//game loop
        printf("\n");
        
        char enemy[20];
        int reward,amount;

        char command[100];
        sprintf(command, "python quest.py %d %d", hp, def);
        system(command);

        FILE *f = fopen("quest.txt", "r");
        if (f != NULL) {
            int result=fscanf(f, "%19[^|]|%d|%d", enemy, &amount, &reward);
            if(result==3){
                printf("\n___________________");
                printf("\nQUEST:\n");
                printf("Enemy: %s\n", enemy);
                printf("Amount: %d\n", amount);
                printf("Reward: %d coins\n", reward);
                printf("___________________\n");
            }else{
                printf("Quest error");
            }
            fclose(f);
        }
        battle(enemy,reward,amount,&hp,&def,&atk,&coin,&itemCount,inventory);
        coin+=reward;
        printf("You got %d coins\n", reward);


        printf("\nYou finished one round\n");
        options=0;
        while (1) {
            printf("Type 1 for inventory, 2 for characteristics,\n 3 for shop and 4 to continue and 5 for end of the game: ");
            scanf("%d", &options);
            if(options==1){
                showInventory(&itemCount,inventory,&hp,&def,&atk);
            }else if(options==2){
                showCharacter(name,hp,def,coin,atk);
            }else if(options==3){
                showShop(&coin, inventory, &itemCount,&hp,&def,&atk);
            }else if(options==4){
                break;
            }else if(options==5){
                printf("Finish of game :^\n");
                running=0;
            }else{
                printf("Choose something\n");
            }
        }
    
        if(coin>=100){
            printf("You have enough money to retire!!! So end of the game!!!");
            running=0;
        }
    }
    return 0;
}