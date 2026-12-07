#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct { char name[32]; int hp, maxHp, attack, potions, level, xp; } Player;
typedef struct { const char *name; int hp, attack; } Monster;

int choice(int min, int max) {
    char line[128], extra; int n;
    while (1) {
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (sscanf(line, "%d %c", &n, &extra) == 1 && n >= min && n <= max) return n;
        printf("Choose %d-%d: ", min, max);
    }
}
void status(const Player *p) {
    printf("%s | HP %d/%d | ATK %d | Potions %d\n", p->name,p->hp,p->maxHp,p->attack,p->potions);
    printf("Level %d | XP %d/100\n", p->level, p->xp);
}
void reward(Player *p) {
    p->xp += 50; p->potions++;
    if (p->xp >= 100) {
        p->xp -= 100; p->level++;
        p->maxHp += 20; p->attack += 5; p->hp = p->maxHp;
        puts("Level up!");
    }
}
void battle(Player *p) {
    Monster m = {"Slime", 50, 8};
    while (p->hp > 0 && m.hp > 0) {
        int damage = m.attack + rand()%5;
        printf("HP %d | %s HP %d\n1.Attack 2.Defend 3.Heal 4.Run: ",p->hp,m.name,m.hp);
        switch(choice(1,4)) {
            case 1: m.hp -= p->attack + rand()%6; break;
            case 2: damage /= 2; break;
            case 3:
                if (p->potions == 0) { puts("No potions!"); continue; }
                p->potions--; p->hp += 25;
                if (p->hp > p->maxHp) p->hp = p->maxHp;
                break;
            case 4: puts("Escaped!"); return;
        }
        if (m.hp <= 0) { puts("Victory!"); reward(p); return; }
        p->hp -= damage;
        if (p->hp < 0) p->hp = 0;
        printf("Damage received: %d\n",damage);
    }
    puts("Defeat!");
}
void save(const Player *p) {
    FILE *f = fopen("rpg_save.txt", "w");
    if (!f) { puts("Save failed"); return; }
    int n = fprintf(f, "%d %d %d %d %d %d\n", p->hp, p->maxHp,
                    p->attack, p->potions, p->level, p->xp);
    int result = fclose(f);
    puts(n < 0 || result != 0 ? "Save failed" : "Saved!");
}
void load(Player *p) {
    FILE *f = fopen("rpg_save.txt", "r");
    Player t = *p;
    if (!f) { puts("No save file"); return; }
    int n = fscanf(f, "%d %d %d %d %d %d", &t.hp, &t.maxHp,
                   &t.attack, &t.potions, &t.level, &t.xp);
    fclose(f);
    if (n == 6 && t.hp > 0 && t.hp <= t.maxHp && t.maxHp >= 100
        && t.attack >= 15 && t.potions >= 0 && t.level >= 1
        && t.xp >= 0 && t.xp < 100) {
        *p = t; puts("Loaded!");
    } else puts("Invalid save");
}
int main(void) {
    Player p = {"Hero",100,100,15,3,1,0};
    srand((unsigned)time(NULL));
    while (p.hp > 0) {
        puts("\n=== TEXT RPG ===\n1.Status 2.Battle 3.Rest 4.Exit 5.Save 6.Load");
        switch(choice(1,6)) {
            case 1: status(&p); break;
            case 2: battle(&p); break;
            case 3: p.hp = p.maxHp; puts("Restored HP!"); break;
            case 4: return 0;
            case 5: save(&p); break;
            case 6: load(&p); break;
        }
    }
    puts("Game over."); return 0;
}
