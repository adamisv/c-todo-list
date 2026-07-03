#include <stdio.h>
#include <string.h>

int main() {
	int count = 0; // Původní 'pocet'
	
	// OTEVŘENÍ PRO ČTENÍ: Otevřeme soubor, abychom zjistili aktuální počet řádků
	FILE *check_file = fopen("tasks.txt", "r"); // Původní 'kontrola' a 'ukoly.txt'
	if (check_file != NULL) {
		int character; // Původní 'znak'
		
		// fgetc čte soubor znak po znaku. EOF znamená konec souboru.
		while ((character = fgetc(check_file)) != EOF) {
			if (character == '\n') {
				count++; 
			}
		}
		fclose(check_file); 
	}
	
	// OTEVŘENÍ PRO ZÁPIS: Režim "a" (append) přidává text na konec a nemaže stará data
	FILE *tasks_file = fopen("tasks.txt", "a"); // Původní 'ukoly'
	if (tasks_file == NULL) {
		printf("Error: Could not open file!"); 
		return 1; 
	}
	
	char task[100]; // Původní 'ukol'
	char repeat;    // Původní 'opakovani'
	
	do {
		printf("Enter a task into your TO-DO-LIST:\n");
		fgets(task, 100, stdin);
		
		// OPRAVA ENTERU: strcspn najde Enter z klávesnice a nahradí ho nulou (konec textu)
		task[strcspn(task, "\n")] = 0;
		
		// ++count nejdříve zvětší číslo o 1 a až pak ho zapíše do souboru
		fprintf(tasks_file, "%d. %s\n", ++count, task);
		
		printf("\nDo you want to continue? (y/n) : ");
		scanf(" %c", &repeat);
		
		// ČIŠTĚNÍ PAMĚTI: Sežere zapomenutý Enter po scanf, aby příští fgets neskipovalo
		getchar(); 
		
	} while(repeat == 'y' || repeat == 'Y');
	
	fclose(tasks_file);
	printf("\n\nThe task was successfully written to your list :)");
	
	return 0; 
}
