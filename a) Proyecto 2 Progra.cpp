#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

void imput_estudiantes(int &codigo, string &nombre, string &apellido, string &carrera, int &semestre, string &correo, int &edad, string &estado){
	do {
	string linea, datosStr;
    cout << "Ingrese los datos (Codigo Unico,Nombres,Apellidos,Carrera,Numero de Semestre,Correo,Edad,Estado):\n";
    getline(cin, linea);
    stringstream ss(linea);
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> codigo;
    getline(ss, nombre, ',');
    getline(ss, apellido, ',');
    getline(ss, carrera, ',');
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> semestre;
    getline(ss, correo, ',');
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> edad;
    getline(ss, estado);
    } while (semestre < 0 || edad < 0);
}

void save_estudiantes(int &codigo, string &nombre, string &apellido, string &carrera, int &semestre, string &correo, int &edad, string &estado){
    ofstream archivo("estudiantes.csv", ios::app);
    archivo << codigo << ","
            << nombre << ","
            << apellido << ","
            << carrera << ","
            << semestre << ","
            << correo << ","
            << edad << ","
            << estado << endl;
    archivo.close();
}

void actualizar_estudiante_por_codigo(int codigoBuscado) {
    ifstream archivo("estudiantes.csv");
    ofstream temp("temp.csv");
    string linea;
    bool actualizado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr;
        int codigo;
        getline(ss, codigoStr, ',');
        stringstream(codigoStr) >> codigo;
        if (codigo == codigoBuscado) {
            int nuevoCodigo, nuevoSemestre, nuevaEdad;
            string nuevoNombre, nuevoApellido, nuevaCarrera, nuevoCorreo, nuevoEstado;
            cout << "\n--- INGRESE LOS NUEVOS DATOS ---\n";
            imput_estudiantes(nuevoCodigo, nuevoNombre, nuevoApellido, nuevaCarrera, nuevoSemestre, nuevoCorreo, nuevaEdad, nuevoEstado);
            temp << nuevoCodigo << ","
                 << nuevoNombre << ","
                 << nuevoApellido << ","
                 << nuevaCarrera << ","
                 << nuevoSemestre << ","
                 << nuevoCorreo << ","
                 << nuevaEdad << ","
                 << nuevoEstado << endl;
            actualizado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("estudiantes.csv");
    rename("temp.csv", "estudiantes.csv");
    if (actualizado) {
        cout << "Estudiante actualizado correctamente.\n";
    } else {
        cout << "Estudiante no encontrado.\n";
    }
}

void eliminar_estudiante_por_codigo(int codigoBuscado) {
    ifstream archivo("estudiantes.csv");
    ofstream temp("temp.csv");
    string linea;
    bool eliminado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr;
        int codigo;
        getline(ss, codigoStr, ',');
        stringstream(codigoStr) >> codigo;
        if (codigo == codigoBuscado) {
            eliminado = true; 
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("estudiantes.csv");
    rename("temp.csv", "estudiantes.csv");
    if (eliminado) {
        cout << "Estudiante eliminado correctamente.\n";
    } else {
        cout << "Estudiante no encontrado.\n";
    }
}

void mostrar_estudiantes() {
    ifstream archivo("estudiantes.csv");
    string linea;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo de estudiantes.\n";
        return;
    }
    cout << "\n--- LISTA DE ESTUDIANTES ---\n";
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}

void buscar_estudiante_codigo(int codigoBuscado) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string dato;
        int codigo;
        getline(ss, dato, ',');
        stringstream(dato) >> codigo;
        if (codigo == codigoBuscado) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
        archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}
    
    void buscar_estudiante_nombre(string nombreBuscado) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        if (nombre == nombreBuscado) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void buscar_estudiante_apellido(string apellidoBuscado) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre, apellido;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        if (apellido == apellidoBuscado) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void buscar_estudiante_carrera(string carreraBuscada) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre, apellido, carrera;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, carrera, ',');
        if (carrera == carreraBuscada) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void buscar_estudiante_semestre(int semestreBuscado) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre, apellido, carrera, semestreStr;
        int semestre;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, carrera, ',');
        getline(ss, semestreStr, ',');
        stringstream(semestreStr) >> semestre;	
        if (semestre == semestreBuscado) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void buscar_estudiante_correo(string correoBuscado) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre, apellido, carrera, semestreStr, correo;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, carrera, ',');
        getline(ss, semestreStr, ',');
        getline(ss, correo, ',');
        if (correo == correoBuscado) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void buscar_estudiante_edad(int edadBuscada) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre, apellido, carrera, semestreStr, correo, edadStr;
        int edad;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, carrera, ',');
        getline(ss, semestreStr, ',');
        getline(ss, correo, ',');
        getline(ss, edadStr, ',');
        stringstream(edadStr) >> edad;
        if (edad == edadBuscada) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void buscar_estudiante_estado(string estadoBuscado) {
    ifstream archivo("estudiantes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo estudiantes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo, nombre, apellido, carrera, semestreStr, correo, edadStr, estado;
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, carrera, ',');
        getline(ss, semestreStr, ',');
        getline(ss, correo, ',');
        getline(ss, edadStr, ',');
        getline(ss, estado);
        if (estado == estadoBuscado) {
            cout << "\n--- ESTUDIANTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

void imput_docentes(int &codigo, string &nombre, string &apellido, string &facultad, string &titulo, string &correo, int &experiencia, string &estado){
	do {
	string linea, datosStr;
    cout << "Ingrese los datos (Codigo Unico,Nombres,Apellidos,Facultad,Titulo,Correo,Años de experiencia,Estado):\n";
    getline(cin, linea);
    stringstream ss(linea);
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> codigo;
    getline(ss, nombre, ',');
    getline(ss, apellido, ',');
    getline(ss, facultad, ',');
    getline(ss, titulo, ',');
    getline(ss, correo, ',');
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> experiencia;
    getline(ss, estado);
    } while (experiencia < 0);
}

void save_docentes(int &codigo, string &nombre, string &apellido, string &facultad, string &titulo, string &correo, int &experiencia, string &estado){
    ofstream archivo("docentes.csv", ios::app);
    archivo << codigo << ","
            << nombre << ","
            << apellido << ","
            << facultad << ","
            << titulo << ","
            << correo << ","
            << experiencia << ","
            << estado << endl;
    archivo.close();
}

void actualizar_docente_por_codigo(int codigoBuscado) {
    ifstream archivo("docentes.csv");
    ofstream temp("temp.csv");
    string linea;
    bool actualizado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr;
        int codigo;
        getline(ss, codigoStr, ',');
        stringstream(codigoStr) >> codigo;
        if (codigo == codigoBuscado) {
            int nuevoCodigo, nuevaExperiencia;
            string nuevoNombre, nuevoApellido, nuevaFacultad, nuevoTitulo, nuevoCorreo, nuevoEstado;
            cout << "\n--- INGRESE LOS NUEVOS DATOS ---\n";
            imput_docentes(nuevoCodigo, nuevoNombre, nuevoApellido, nuevaFacultad, nuevoTitulo, nuevoCorreo, nuevaExperiencia, nuevoEstado);
            temp << nuevoCodigo << ","
                 << nuevoNombre << ","
                 << nuevoApellido << ","
                 << nuevaFacultad << ","
                 << nuevoTitulo << ","
                 << nuevoCorreo << ","
                 << nuevaExperiencia << ","
                 << nuevoEstado << endl;
            actualizado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("docentes.csv");
    rename("temp.csv", "docentes.csv");
    if (actualizado) {
        cout << "Docente actualizado correctamente.\n";
    } else {
        cout << "Docente no encontrado.\n";
    }
}

void eliminar_docente_por_codigo(int codigoBuscado) {
    ifstream archivo("docentes.csv");
    ofstream temp("temp.csv");
    string linea;
    bool eliminado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr;
        int codigo;
        getline(ss, codigoStr, ',');
        stringstream(codigoStr) >> codigo;
        if (codigo == codigoBuscado) {
            eliminado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("docentes.csv");
    rename("temp.csv", "docentes.csv");
    if (eliminado) {
        cout << "Docente eliminado correctamente.\n";
    } else {
        cout << "Docente no encontrado.\n";
    }
}

void mostrar_docentes() {
    ifstream archivo("docentes.csv");
    string linea;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo de docentes.\n";
        return;
    }
    cout << "\n--- LISTA DE DOCENTES ---\n";
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}

void buscar_docente_codigo(int codigoBuscado) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr;
        int codigo;
        getline(ss, codigoStr, ',');
        stringstream(codigoStr) >> codigo;
        if (codigo == codigoBuscado) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void buscar_docente_nombre(string nombreBuscado) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        if (nombre == nombreBuscado) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void buscar_docente_apellido(string apellidoBuscado) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre, apellido;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        if (apellido == apellidoBuscado) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void buscar_docente_facultad(string facultadBuscada) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre, apellido, facultad;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, facultad, ',');
        if (facultad == facultadBuscada) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void buscar_docente_titulo(string tituloBuscado) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre, apellido, facultad, titulo;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, facultad, ',');
        getline(ss, titulo, ',');
        if (titulo == tituloBuscado) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void buscar_docente_correo(string correoBuscado) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre, apellido, facultad, titulo, correo;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, facultad, ',');
        getline(ss, titulo, ',');
        getline(ss, correo, ',');
        if (correo == correoBuscado) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void buscar_docente_experiencia(int experienciaBuscada) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre, apellido, facultad, titulo, correo, experienciaStr;
        int experiencia;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, facultad, ',');
        getline(ss, titulo, ',');
        getline(ss, correo, ',');
        getline(ss, experienciaStr, ',');
        stringstream(experienciaStr) >> experiencia;	
        if (experiencia == experienciaBuscada) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n"	;
    }
}

void buscar_docente_estado(string estadoBuscado) {
    ifstream archivo("docentes.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo docentes.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigoStr, nombre, apellido, facultad, titulo, correo, experienciaStr, estado;
        getline(ss, codigoStr, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, facultad, ',');
        getline(ss, titulo, ',');
        getline(ss, correo, ',');
        getline(ss, experienciaStr, ',');
        getline(ss, estado);	
        if (estado == estadoBuscado) {
            cout << "\n--- DOCENTE ENCONTRADO ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Docente no encontrado.\n";
    }
}

void imput_materias(string &codigo, string &materia, string &carrera, int &semestre, int &creditos, int &horas, string &docente, string &estado){
	do {
	string linea, datosStr;
    cout << "Ingrese los datos (Codigo,Materia,Carrera,Numero de Semestre,Numero de Creditos,Numero de Horas semanales,Nombre del docente,Estado):\n";
    getline(cin, linea);
    stringstream ss(linea);
    getline(ss, codigo, ',');
    getline(ss, materia, ',');
    getline(ss, carrera, ',');
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> semestre;
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> creditos;
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> horas;
    getline(ss, docente, ',');
    getline(ss, estado);
    } while (semestre < 0 || creditos < 0 || horas < 0);
}

void save_materias(string &codigo, string &materia, string &carrera, int &semestre, int &creditos, int &horas, string &docente, string &estado){
    ofstream archivo("materias.csv", ios::app);
    archivo << codigo << ","
            << materia << ","
            << carrera << ","
            << semestre << ","
            << creditos << ","
            << horas << ","
            << docente << ","
            << estado << endl;
    archivo.close();
}

void actualizar_materia_por_codigo(string codigoBuscado) {
    ifstream archivo("materias.csv");
    ofstream temp("temp.csv");
    string linea;
    bool actualizado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir archivos.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo;
        getline(ss, codigo, ',');
        if (codigo == codigoBuscado) {
            int nuevoSemestre, nuevosCreditos, nuevasHoras;
            string nuevoCodigo, nuevaMateria, nuevaCarrera, nuevoDocente, nuevoEstado;
            cout << "\n--- INGRESE LOS NUEVOS DATOS ---\n";
            imput_materias(nuevoCodigo, nuevaMateria, nuevaCarrera, nuevoSemestre, nuevosCreditos, nuevasHoras, nuevoDocente, nuevoEstado
            );
            temp << nuevoCodigo << ","
                 << nuevaMateria << ","
                 << nuevaCarrera << ","
                 << nuevoSemestre << ","
                 << nuevosCreditos << ","
                 << nuevasHoras << ","
                 << nuevoDocente << ","
                 << nuevoEstado << endl;
            actualizado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("materias.csv");
    rename("temp.csv", "materias.csv");
    if (actualizado) {
        cout << "Materia actualizada correctamente.\n";
    } else {
        cout << "Materia no encontrada.\n";
    }
}

void eliminar_materia_por_codigo(string codigoBuscado) {
    ifstream archivo("materias.csv");
    ofstream temp("temp.csv");
    string linea;
    bool eliminado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo;
        getline(ss, codigo, ',');
        if (codigo == codigoBuscado) {
            eliminado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("materias.csv");
    rename("temp.csv", "materias.csv");
    if (eliminado) {
        cout << "Materia eliminada correctamente.\n";
    } else {
        cout << "Materia no encontrada.\n";
    }
}

void mostrar_materias() {
    ifstream archivo("materias.csv");
    string linea;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo materias.csv\n";
        return;
    }
    cout << "\n--- LISTA DE MATERIAS ---\n";
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}

    void imput_notas(string &nombre, string &apellido, string &materia, string &codigo, float &b1, float &b2, float &supletorio){
	do {
	string linea, datosStr;
    cout << "Ingrese los datos (Nombres,Apellidos,Materia,Codigo de Materia,Nota Bimestre 1,Nota Bimestre 2,Nota Supletorio):\n";
	getline(cin, linea);
    stringstream ss(linea);
    getline(ss, nombre, ',');
    getline(ss, apellido, ',');
    getline(ss, materia, ',');
    getline(ss, codigo, ',');
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> b1;
    getline(ss, datosStr, ',');
    stringstream(datosStr) >> b2;
    getline(ss, datosStr);
    stringstream(datosStr) >> supletorio;
	} while (b1 < 0 || b1 > 20 || b2 < 0 || b2 > 20 || supletorio < 0 || supletorio > 40);
}

float calc_notaFinal(float b1, float b2){
    return b1 + b2;
}

string calc_estado(float notaFinal, float supletorio){
    if (notaFinal < 16){
        return "Reprobado";
    }
    else if (notaFinal < 28){
        if (supletorio < 24){
            return "Reprobado";
        }
        else if (notaFinal + supletorio >= 48){
            return "Aprobado";
        }
        else{
            return "Reprobado";
        }
    }
    else{
        return "Aprobado";
    }
}

void save_notas(string nombre, string apellido, string materia, string codigo, float b1, float b2, float supletorio){
    float notaFinal = calc_notaFinal(b1, b2);
    string estado = calc_estado(notaFinal, supletorio);
    ofstream archivo("notas.csv", ios::app);
    archivo << nombre << ","
            << apellido << ","
            << materia << ","
            << codigo << ","
            << b1 << ","
            << b2 << ","
            << supletorio << ","
            << notaFinal << ","
            << estado << endl;
    archivo.close();
}

void actualizar_notas_por_codigo(string codigoBuscado) {
    ifstream archivo("notas.csv");
    ofstream temp("temp.csv");
    string linea;
    bool actualizado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string nombre, apellido, materia, codigo;
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, materia, ',');
        getline(ss, codigo, ',');
        if (codigo == codigoBuscado) {
            string nuevoNombre, nuevoApellido, nuevaMateria, nuevoCodigo;
            float nuevoB1, nuevoB2, nuevoSupletorio;
            cout << "\n--- INGRESE LOS NUEVOS DATOS ---\n";
            imput_notas(nuevoNombre, nuevoApellido, nuevaMateria, nuevoCodigo, nuevoB1, nuevoB2, nuevoSupletorio);
            float nuevaNotaFinal = calc_notaFinal(nuevoB1, nuevoB2);
            string nuevoEstado = calc_estado(nuevaNotaFinal, nuevoSupletorio);
            temp << nuevoNombre << ","
                 << nuevoApellido << ","
                 << nuevaMateria << ","
                 << nuevoCodigo << ","
                 << nuevoB1 << ","
                 << nuevoB2 << ","
                 << nuevoSupletorio << ","
                 << nuevaNotaFinal << ","
                 << nuevoEstado << endl;
            actualizado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("notas.csv");
    rename("temp.csv", "notas.csv");
    if (actualizado) {
        cout << "Notas actualizadas correctamente.\n";
    } else {
        cout << "Notas no encontradas.\n";
    }
}

void eliminar_notas_por_codigo(string codigoBuscado) {
    ifstream archivo("notas.csv");
    ofstream temp("temp.csv");
    string linea;
    bool eliminado = false;
    if (!archivo.is_open() || !temp.is_open()) {
        cout << "Error al abrir el archivo.\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string codigo;
        getline(ss, codigo, ',');
        if (codigo == codigoBuscado) {
            eliminado = true;
        } else {
            temp << linea << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("notas.csv");
    rename("temp.csv", "notas.csv");
    if (eliminado) {
        cout << "Notas eliminadas correctamente.\n";
    } else {
        cout << "Notas no encontradas.\n";
    }
}

void mostrar_notas() {
    ifstream archivo("notas.csv");
    string linea;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo notas.csv\n";
        return;
    }
    cout << "\n--- LISTA DE NOTAS ---\n";
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}

void buscar_notas_nombre(string nombreBuscado) {
    ifstream archivo("notas.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo notas.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string nombre;
        getline(ss, nombre, ',');
        if (nombre == nombreBuscado) {
            cout << "\n--- NOTAS ENCONTRADAS ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Notas no encontradas.\n";
    }
}

void buscar_notas_apellido(string apellidoBuscado) {
    ifstream archivo("notas.csv");
    string linea;
    bool encontrado = false;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo notas.csv\n";
        return;
    }
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string nombre, apellido;
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        if (apellido == apellidoBuscado) {
            cout << "\n--- NOTAS ENCONTRADAS ---\n";
            cout << linea << endl;
            encontrado = true;
        }
    }
    archivo.close();
    if (!encontrado) {
        cout << "Notas no encontradas.\n";
    }
}

void imput_publicacion(string &tituloPublicacion, string &contenido, string &fecha) {
    cout << "Ingrese titulo de la publicacion: ";
    getline(cin, tituloPublicacion);
    cout << "Ingrese contenido de la publicacion:\n";
    getline(cin, contenido);
    cout << "Ingrese fecha (DD/MM/AAAA): ";
    getline(cin, fecha);
}

void save_publicacion(string tipo, string codigo, string nombre, string apellido, string tituloPublicacion, string contenido, string fecha) {
    ofstream archivo("publicaciones.csv", ios::app);
    archivo << tipo << ","
            << codigo << ","
            << nombre << ","
            << apellido << ","
            << tituloPublicacion << ","
            << "\"" << contenido << "\"" << ","
            << fecha << endl;
    archivo.close();
}

void publicar_como_estudiante() {
	int codigo, semestre, edad;
    string nombre, apellido, carrera, correo, estado;
    imput_estudiantes(codigo, nombre, apellido, carrera, semestre, correo, edad, estado);
    string tituloPublicacion, contenido, fecha;
    imput_publicacion(tituloPublicacion, contenido, fecha);
    string codigoStr;
    stringstream ss;
    ss << codigo;
    codigoStr = ss.str();
    save_publicacion("Estudiante", codigoStr, nombre, apellido, tituloPublicacion, contenido, fecha);
    cout << "Publicacion registrada correctamente.\n";
}

void publicar_como_docente() {
    int codigo, experiencia;
    string nombre, apellido, facultad, titulo, correo, estado;
    imput_docentes(codigo, nombre, apellido, facultad, titulo, correo, experiencia, estado);
    string tituloPublicacion, contenido, fecha;
    imput_publicacion(tituloPublicacion, contenido, fecha);
    string codigoStr;
    stringstream ss;
    ss << codigo;
    codigoStr = ss.str();
    save_publicacion("Docente", codigoStr, nombre, apellido, tituloPublicacion, contenido, fecha);
    cout << "Publicacion registrada correctamente.\n";
}

void mostrar_publicaciones() {
    ifstream archivo("publicaciones.csv");
    string linea;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo publicaciones.csv\n";
        return;
    }
    cout << "\n========== PUBLICACIONES ==========\n";
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string tipo, codigo, nombre, apellido, tituloPublicacion, contenido, fecha;
        getline(ss, tipo, ',');
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, tituloPublicacion, ',');
        getline(ss, contenido, '"');
        getline(ss, contenido, '"');
        getline(ss, fecha);
        cout << "\nTipo: " << tipo << endl;
        cout << "Autor: " << nombre << " " << apellido << endl;
        cout << "Codigo: " << codigo << endl;
        cout << "Titulo: " << tituloPublicacion << endl;
        cout << "Contenido: " << contenido << endl;
        cout << "Fecha: " << fecha << endl;
        cout << "----------------------------------\n";
    }
    archivo.close();
}

void imput_investigacion(string &tituloInvestigacion, string &descripcion, string &fecha) {
    cout << "Ingrese titulo de la investigacion: ";
    getline(cin, tituloInvestigacion);
    cout << "Ingrese descripcion de la investigacion:\n";
    getline(cin, descripcion);
    cout << "Ingrese fecha (DD/MM/AAAA): ";
    getline(cin, fecha);
}

void save_investigacion(string tipo, string codigo, string nombre, string apellido, string tituloInvestigacion, string descripcion, string fecha) {
    ofstream archivo("investigaciones.csv", ios::app);
    archivo << tipo << ","
            << codigo << ","
            << nombre << ","
            << apellido << ","
            << tituloInvestigacion << ","
            << "\"" << descripcion << "\"" << ","
            << fecha << endl;
    archivo.close();
}

void investigar_como_estudiante() {
	int codigo, semestre, edad;
    string nombre, apellido, carrera, correo, estado;
    imput_estudiantes(codigo, nombre, apellido, carrera, semestre, correo, edad, estado);
    string tituloInvestigacion, descripcion, fecha;
    imput_investigacion(tituloInvestigacion, descripcion, fecha);
    string codigoStr;
    stringstream ss;
    ss << codigo;
    codigoStr = ss.str();
    save_investigacion("Estudiante", codigoStr, nombre, apellido, tituloInvestigacion, descripcion, fecha);
    cout << "Investigacion registrada correctamente.\n";
}

void investigar_como_docente() {
    int codigo, experiencia;
    string nombre, apellido, facultad, titulo, correo, estado;
    imput_docentes(codigo, nombre, apellido, facultad, titulo, correo, experiencia, estado);
    string tituloInvestigacion, descripcion, fecha;
    imput_investigacion(tituloInvestigacion, descripcion, fecha);
    string codigoStr;
    stringstream ss;
    ss << codigo;
    codigoStr = ss.str();
    save_investigacion("Docente", codigoStr, nombre, apellido, tituloInvestigacion, descripcion, fecha);
    cout << "Investigacion registrada correctamente.\n";
}

void mostrar_investigaciones() {
    ifstream archivo("investigaciones.csv");
    string linea;
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo investigaciones.csv\n";
        return;
    }
    cout << "\n========== INVESTIGACIONES ==========\n";
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string tipo, codigo, nombre, apellido, tituloInvestigacion, descripcion, fecha;
        getline(ss, tipo, ',');
        getline(ss, codigo, ',');
        getline(ss, nombre, ',');
        getline(ss, apellido, ',');
        getline(ss, tituloInvestigacion, ',');
        getline(ss, descripcion, '"');
        getline(ss, descripcion, '"');
        getline(ss, fecha);
        cout << "\nTipo: " << tipo << endl;
        cout << "Autor: " << nombre << " " << apellido << endl;
        cout << "Codigo: " << codigo << endl;
        cout << "Titulo de la investigacion: " << tituloInvestigacion << endl;
        cout << "Descripcion: " << descripcion << endl;
        cout << "Fecha: " << fecha << endl;
        cout << "----------------------------------\n";
    }
    archivo.close();
}

int main() {
    int opPrincipal;
    do {
        cout << "\n===== MENU PRINCIPAL =====\n";
        cout << "1. Gestion de sistema academico\n";
        cout << "2. Gestion de publicaciones e investigaciones\n";
        cout << "3. Salir\n";
        cout << "Opcion: ";
        cin >> opPrincipal;
        cin.ignore();
        switch (opPrincipal) {
        //1. SISTEMA ACADEMICO
        case 1: {
            int opAcademico;
            do {
                cout << "\n--- SISTEMA ACADEMICO ---\n";
                cout << "1. Estudiantes\n2. Docentes\n3. Materias\n4. Notas\n5. Volver\n";
                cout << "Opcion: ";
                cin >> opAcademico;
                cin.ignore();
                // ESTUDIANTES
                if (opAcademico == 1) {
                    int opEst;
                    do {
                        cout << "\n--- ESTUDIANTES ---\n";
                        cout << "1. Ingresar\n2. Actualizar\n3. Eliminar\n4. Mostrar\n5. Buscar\n6. Volver\n";
                        cout << "Opcion: ";
                        cin >> opEst;
                        cin.ignore();
                        if (opEst == 1) {
                            int codigo, semestre, edad;
                            string nombre, apellido, carrera, correo, estado;
                            imput_estudiantes(codigo, nombre, apellido, carrera, semestre, correo, edad, estado);
                            save_estudiantes(codigo, nombre, apellido, carrera, semestre, correo, edad, estado);
                        }
                        else if (opEst == 2) {
                            int codigo;
                            cout << "Codigo: ";
                            cin >> codigo;
                            cin.ignore();
                            actualizar_estudiante_por_codigo(codigo);
                        }
                        else if (opEst == 3) {
                            int codigo;
                            cout << "Codigo: ";
                            cin >> codigo;
                            cin.ignore();
                            eliminar_estudiante_por_codigo(codigo);
                        }
                        else if (opEst == 4) {
                            mostrar_estudiantes();
                        }
                        else if (opEst == 5) {
                            int opBus;
                            cout << "\nBuscar por:\n";
                            cout << "1. Codigo\n2. Nombre\n3. Apellido\n4. Carrera\n5. Semestre\n6. Correo\n7. Edad\n8. Estado\n";
                            cout << "Opcion: ";
                            cin >> opBus;
                            cin.ignore();
                            string txt;
                            int num;
                            switch (opBus) {
                                case 1: cin >> num; cin.ignore(); buscar_estudiante_codigo(num); break;
                                case 2: getline(cin, txt); buscar_estudiante_nombre(txt); break;
                                case 3: getline(cin, txt); buscar_estudiante_apellido(txt); break;
                                case 4: getline(cin, txt); buscar_estudiante_carrera(txt); break;
                                case 5: cin >> num; cin.ignore(); buscar_estudiante_semestre(num); break;
                                case 6: getline(cin, txt); buscar_estudiante_correo(txt); break;
                                case 7: cin >> num; cin.ignore(); buscar_estudiante_edad(num); break;
                                case 8: getline(cin, txt); buscar_estudiante_estado(txt); break;
                            }
                        }
                    } while (opEst != 6);
                }
                // DOCENTES
                else if (opAcademico == 2) {
                    int opDoc;
                    do {
                        cout << "\n--- DOCENTES ---\n";
                        cout << "1. Ingresar\n2. Actualizar\n3. Eliminar\n4. Mostrar\n5. Buscar\n6. Volver\n";
                        cout << "Opcion: ";
                        cin >> opDoc;
                        cin.ignore();
                        if (opDoc == 1) {
                            int codigo, experiencia;
                            string nombre, apellido, facultad, titulo, correo, estado;
                            imput_docentes(codigo, nombre, apellido, facultad, titulo, correo, experiencia, estado);
                            save_docentes(codigo, nombre, apellido, facultad, titulo, correo, experiencia, estado);
                        }
                        else if (opDoc == 2) {
                            int codigo;
                            cout << "Codigo: ";
                            cin >> codigo;
                            cin.ignore();
                            actualizar_docente_por_codigo(codigo);
                        }
                        else if (opDoc == 3) {
                            int codigo;
                            cout << "Codigo: ";
                            cin >> codigo;
                            cin.ignore();
                            eliminar_docente_por_codigo(codigo);
                        }
                        else if (opDoc == 4) {
                            mostrar_docentes();
                        }
                        else if (opDoc == 5) {
                            int opBus;
                            cout << "\nBuscar por:\n";
                            cout << "1. Codigo\n2. Nombre\n3. Apellido\n4. Facultad\n5. Titulo\n6. Correo\n7. Experiencia\n8. Estado\n";
                            cout << "Opcion: ";
                            cin >> opBus;
                            cin.ignore();
                            string txt;
                            int num;
                            switch (opBus) {
                                case 1: cin >> num; cin.ignore(); buscar_docente_codigo(num); break;
                                case 2: getline(cin, txt); buscar_docente_nombre(txt); break;
                                case 3: getline(cin, txt); buscar_docente_apellido(txt); break;
                                case 4: getline(cin, txt); buscar_docente_facultad(txt); break;
                                case 5: getline(cin, txt); buscar_docente_titulo(txt); break;
                                case 6: getline(cin, txt); buscar_docente_correo(txt); break;
                                case 7: cin >> num; cin.ignore(); buscar_docente_experiencia(num); break;
                                case 8: getline(cin, txt); buscar_docente_estado(txt); break;
                            }
                        }
                    } while (opDoc != 6);
                }
                // MATERIAS
                else if (opAcademico == 3) {
                    int opMat;
                    do {
                        cout << "\n--- MATERIAS ---\n";
                        cout << "1. Ingresar\n2. Actualizar\n3. Eliminar\n4. Mostrar\n5. Volver\n";
                        cout << "Opcion: ";
                        cin >> opMat;
                        cin.ignore();
                        if (opMat == 1) {
                            string codigo, materia, carrera, docente, estado;
                            int semestre, creditos, horas;
                            imput_materias(codigo, materia, carrera, semestre, creditos, horas, docente, estado);
                            save_materias(codigo, materia, carrera, semestre, creditos, horas, docente, estado);
                        }
                        else if (opMat == 2) {
                            string codigo;
                            cout << "Codigo: ";
                            getline(cin, codigo);
                            actualizar_materia_por_codigo(codigo);
                        }
                        else if (opMat == 3) {
                            string codigo;
                            cout << "Codigo: ";
                            getline(cin, codigo);
                            eliminar_materia_por_codigo(codigo);
                        }
                        else if (opMat == 4) {
                            mostrar_materias();
                        }
                    } while (opMat != 5);
                }
                // NOTAS
                else if (opAcademico == 4) {
                    int opNotas;
                    do {
                        cout << "\n--- NOTAS ---\n";
                        cout << "1. Ingresar\n2. Actualizar\n3. Eliminar\n4. Mostrar\n5. Buscar\n6. Volver\n";
                        cout << "Opcion: ";
                        cin >> opNotas;
                        cin.ignore();
                        if (opNotas == 1) {
                            string nombre, apellido, materia, codigo;
                            float b1, b2, sup;
                            imput_notas(nombre, apellido, materia, codigo, b1, b2, sup);
                            save_notas(nombre, apellido, materia, codigo, b1, b2, sup);
                        }
                        else if (opNotas == 2) {
                            string codigo;
                            cout << "Codigo materia: ";
                            getline(cin, codigo);
                            actualizar_notas_por_codigo(codigo);
                        }
                        else if (opNotas == 3) {
                            string codigo;
                            cout << "Codigo materia: ";
                            getline(cin, codigo);
                            eliminar_notas_por_codigo(codigo);
                        }
                        else if (opNotas == 4) {
                            mostrar_notas();
                        }
                        else if (opNotas == 5) {
                            int opBus;
                            cout << "1. Buscar por nombre\n2. Buscar por apellido\n";
                            cout << "Opcion: ";
                            cin >> opBus;
                            cin.ignore();
                            string txt;
                            getline(cin, txt);
                            if (opBus == 1) buscar_notas_nombre(txt);
                            else buscar_notas_apellido(txt);
                        }
                    } while (opNotas != 6);
                }
            } while (opAcademico != 5);
            break;
        }
        // PUBLICACIONES E INVESTIGACIONES
        case 2: {
            int opPub;
            do {
                cout << "\n--- PUBLICACIONES E INVESTIGACIONES ---\n";
                cout << "1. Publicaciones\n2. Investigaciones\n3. Volver\n";
                cout << "Opcion: ";
                cin >> opPub;
                cin.ignore();
                if (opPub == 1) {
                    int op;
                    cout << "1. Publicar como estudiante\n2. Publicar como docente\n3. Mostrar publicaciones\n";
                    cout << "Opcion: ";
                    cin >> op;
                    cin.ignore();
                    if (op == 1) publicar_como_estudiante();
                    else if (op == 2) publicar_como_docente();
                    else mostrar_publicaciones();
                }
                else if (opPub == 2) {
                    int op;
                    cout << "1. Investigar como estudiante\n2. Investigar como docente\n3. Mostrar investigaciones\n";
                    cout << "Opcion: ";
                    cin >> op;
                    cin.ignore();
                    if (op == 1) investigar_como_estudiante();
                    else if (op == 2) investigar_como_docente();
                    else mostrar_investigaciones();
                }
            } while (opPub != 3);
            break;
        }
        case 3:
            cout << "Saliendo del sistema...\n";
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    } while (opPrincipal != 3);
    return 0;
}
