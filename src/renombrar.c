
#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <errno.h>
#include <xlsxio_read.h>

typedef unsigned char byte;

void saltando(const char* name, const char* prob) {
        printf("Saltando: \"%s\" %s\n", name, prob);
}

char* concat(const char* s1, const char* s2) {
        char* result = malloc(strlen(s1) + strlen(s2) + 1);
        return strcat(strcpy(result, s1), s2);
}

int main(int argc, const char* argv[])
{
        if (argc != 2) {
                printf("Uso correcto: renombrar [directorio]\n");
                return -1;
        }

        const char* path = argv[1];
        DIR *dir = opendir(path);

        if (dir == NULL) {
                if (errno == ENOENT) {
                        printf("ERROR: El directorio no existe.\n");
                        return -2;
                }
                printf("ERROR: No se pudo abrir el directorio.\n");
                return -3;
        }

        struct dirent* entry;

        while ((entry = readdir(dir)) != NULL) {

                const char* name = entry->d_name;

                //si no es un archivo
                if (entry->d_type != 8) {
                        saltando(name, "no es un archivo.");
                        continue;
                }

                //si el nombre del archivo no es suficientemente largo
                byte len = strlen(name);
                if (len < 6) {
                        saltando(name,"no es suficientemente largo.");
                }

                //agarrar los últimos cuatro caracteres del nombre
                len--;
                char four[5] = {'\0'};
                for (byte i = len; i >= len-4; i--)
                        four[3-(len-i)] = name[i];
                //comparar "xlsx" con la cadena agarrada
                byte diff = 0;
                for (byte i=0; i<5; i++) {
                        if (four[i] != "xlsx"[i]) {
                                diff = 1;
                                break;
                        } 
                }
                //si la cadena recogida no es idéntica
                if (diff) {
                        saltando(name, "no es XSLX.");
                        continue;
                }

                //abrir el archivo
                xlsxioreader reader;
                char* fullpath = concat(concat(path, "/"), name);
                if ((reader = xlsxioread_open(fullpath)) == NULL) {
                    saltando(name, "no se pudo abrir.");
                    continue;
                }

                printf("%s\n", name);
                char* ap1;
                char* ap2;
                char* nom;

                char* value;
                xlsxioreadersheet sheet = xlsxioread_sheet_open(reader, NULL, XLSXIOREAD_SKIP_EMPTY_ROWS);
                if (sheet != NULL) {
                        //leer siguiente fila
                        byte end = 0;
                        while (xlsxioread_sheet_next_row(sheet)) {
                                //leer siguiente columna
                                while ((value = xlsxioread_sheet_next_cell(sheet)) != NULL) {

                                        if (strcmp(value, "Primer Apellido") == 0) {

                                                ap1 = xlsxioread_sheet_next_cell(sheet);
                                                printf("Primer Apellido: %s\n", ap1);

                                                while (strcmp(xlsxioread_sheet_next_cell(sheet), "Segundo Apellido") != 0)
                                                        ;

                                                ap2 = xlsxioread_sheet_next_cell(sheet);
                                                printf("Segundo Apellido: %s\n", ap2);

                                                while (strcmp(xlsxioread_sheet_next_cell(sheet), "Nombre") != 0)
                                                        ;
                                                        
                                                nom = xlsxioread_sheet_next_cell(sheet);
                                                printf("Nombre: %s\n", nom);

                                                end = 1;
                                                break;
                                        }

                                        xlsxioread_free(value);
                                }
                                if (end)
                                        break;
                        }
                        xlsxioread_sheet_close(sheet);
                }
                xlsxioread_close(reader);

                char* fullname = concat(concat(concat(concat(ap1, " "), ap2), " "), nom);
                printf("Nombre completo: %s\n", fullname);

                char* newname = concat(fullname, ".xlsx");
                if (rename(fullpath, concat(concat(path, "/"), newname)) != 0) {
                        saltando(name, "no se pudo renombrar.\n");
                        continue;
                }

                printf("%s -> %s\n", name, newname);
        }
        closedir(dir);
	return 0;
}
