/****************************************************
* Pontificia Universidad Javeriana
* Autor: Mateo David Guerra
* Fecha: 11 de Noviembre del 2025
* Materia: Sistemas Operativos
* Tema: Directorios
* Descripción: Este código solicita una carpeta para
* mostrar los archivos presentes en la dirección dada
*****************************************************/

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
	/*Inicialización de las variables*/
	DIR *d;
	char nomdir[90], nomfich[90];
	struct stat datos;
	struct dirent *direc;

	/*Se le solicita el directorio al usuario*/
	printf("Introduzca el Nombre de un Directorio: ");
	fgets(nomdir,sizeof(nomdir),stdin);
	nomdir[strlen(nomdir)-1]='\0';

	/*Se verifica que la entrada del usuario se haya capturado correctamente y que tenga un directorio válido*/
	if ((d=opendir(nomdir))==NULL) {
		printf("El directorio no existe\n");
		return -1;
	}
	/*Por cada archivo en el directorio se leen sus características y se imprimen en la consola*/
	while ((direc=readdir(d)) != NULL){
		strcpy(nomfich, nomdir);
		strcat(nomfich, "/");
		strcat(nomfich, direc->d_name);
		stat(nomfich, &datos);
		if (S_ISREG(datos.st_mode))
			printf("Nombre: %s\t| Tamaño: %ld\n",direc->d_name,datos.st_size);
	}
	/*Se cierra el flujo de información con el directorio*/
	closedir(d);
}


