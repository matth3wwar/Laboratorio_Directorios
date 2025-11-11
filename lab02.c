
/****************************************************
* Pontificia Universidad Javeriana
* Autor: Mateo David Guerra
* Fecha: 11 de Noviembre del 2025
* Materia: Sistemas Operativos
* Tema: Directorios: parte 2
* Descripción: Este código solicita una carpeta para
* mostrar los archivos presentes en la dirección dada
*****************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/mman.h>


int main () {
	int er;
	char nomdir[100], nomfich[100], resp[30];
	struct stat atr;
	DIR *d;
	struct dirent *rd1;
	time_t fecha;

	printf ("Nombre directorio\n");
	fgets (nomdir, sizeof (nomdir), stdin);
	nomdir[strlen(nomdir) - 1]='\0';


	fecha=time(&fecha);
	if ((d=opendir(nomdir)) == NULL) {
		printf ("No existe ese directorio \n");
		return -1;
	}
	else {
		while (( rd1 =readdir(d)) != NULL) {
			if ( (strcmp(rd1->d_name, ".")!=0 )&& (strcmp(rd1->d_name, "..")!=0 )){
				strcpy (nomfich, nomdir);
				strcat (nomfich, "/");
				strcat (nomfich, rd1->d_name);
				printf ("fichero :%s:", nomfich);
				er=stat (nomfich, &atr);
				printf ("modo :%#o:", atr.st_mode);
				if ((atr.st_mode & 0400) != 0)
					printf (" permiso R para propietario\n");
				else
					printf (" No permiso R para propietario\n");
				if (S_ISDIR(atr.st_mode)) printf (" Es un directorio \n");
				if (S_ISREG(atr.st_mode))
					/* ficheros modificados en los últimos 10 dias */
					if ( (fecha - 10*24*60*60) < atr.st_mtime) {
						printf ("FICHERO:%s: fecha acceso %s, en sgdos %ld\n",
						rd1->d_name,
						ctime (&atr.st_mtime),atr.st_mtime );
					}
				}
		} /* while*/
		closedir (d);
	}
}/* main*/

/*
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <dirent.h>

int main(){
	/*Inicialización de las variables
	DIR *d;
	char nomdir[90], nomfich[90];
	struct stat datos;
	struct dirent *direc;

	/*Se le solicita el directorio al usuario
	printf("Introduzca el Nombre de un Directorio: ");
	fgets(nomdir,sizeof(nomdir),stdin);
	nomdir[strlen(nomdir)-1]='\0';

	/*Se verifica que la entrada del usuario se haya capturado correctamente y que tenga un directorio válido
	if ((d=opendir(nomdir))==NULL) {
		printf("El directorio no existe\n");
		return -1;
	}
	/*Por cada archivo en el directorio se leen sus características y se imprimen en la consola
	while ((direc=readdir(d)) != NULL){
		strcpy(nomfich, nomdir);
		strcat(nomfich, "/");
		strcat(nomfich, direc->d_name);
		stat(nomfich, &datos);
		if (S_ISREG(datos.st_mode))
			printf("Nombre: %s\t| Tamaño: %ld\n",direc->d_name,datos.st_size);
	}
	/*Se cierra el flujo de información con el directorio
	closedir(d);
}
*/
