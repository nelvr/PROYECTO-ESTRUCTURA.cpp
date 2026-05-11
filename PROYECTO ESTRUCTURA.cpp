//-----------------------------------------------------------------------------------------------------------
//---------------------------------------------    LIBRERIAS  --------------------------------------------------
//-----------------------------------------------------------------------------------------------------------

#include <iostream>
#include <string>
#include <windows.h> //para la vsializacion en el terminal
#include <stdlib.h> //para hacer pausas
using namespace std;


//-----------------------------------------------------------------------------------------------------------
//-------------------------------------   ESTRUCTURAS DE DATOS  ---------------------------------------------
//-----------------------------------------------------------------------------------------------------------
struct NodoEquipamiento {
    int tipo; //1 Defensa (escudo), 2 Arma (blast)
    int subtipo; //1 Laser, 2 EMP, 3 Troyano, 4 Disrupcion, 5 Racimo (Armas) o 1 Escudo Fisico, 2 Escudo Anti-plasma, 3 Escudo Espejo (Defensa)
    int dano=0; //el daño que puede recibir el escudo, o el daño que puede hacer el blast 
    NodoEquipamiento* siguiente=NULL;
};

struct PilaDefensa {
    NodoEquipamiento* tope = NULL;
};

struct ColaArsenal {
    NodoEquipamiento* frente = NULL;
    NodoEquipamiento* final = NULL;
};

struct Operativo {
    int ID_Clave;           
    int clase; //1 Tanque, 2 Asesino, 3 Hacker           
    int bando;  // 1  Neon y 2 para Omega
    int hp_base; 
    PilaDefensa* escudos;
    ColaArsenal* municiones;
};

struct NodoB4 {
    Operativo* ocupantes[3]; 
    NodoB4* hijos[4];         
    int cuenta;              
    bool esHoja;  // Indica si el nodo tiene descendientes

    NodoB4(bool hoja) {
        esHoja = hoja;
        cuenta = 0;
        for (int i = 0; i < 3; i++) ocupantes[i] = NULL;
        for (int i = 0; i < 4; i++) hijos[i] = NULL;
    }
};

//-----------------------------------------------------------------------------------------------------------
//----------------------------------     VARIABLES GLOBALES      --------------------------------------------
//-----------------------------------------------------------------------------------------------------------

const int FILAS = 50;
const int COLSMATRIZ = 150; //seran utilizadas para la impresión del arbol
char lienzo[FILAS][COLSMATRIZ];
int colores[FILAS][COLSMATRIZ];

//-----------------------------------------------------------------------------------------------------------
//----------------------------------     FUNCIONES Y PROCEDIMIENTOS      ------------------------------------
//-----------------------------------------------------------------------------------------------------------

//----------------------------------         AUXILIARES    --------------------------------------------------
//VERIFICAR SI UNA ENTRADA ES NUMERICA
bool esEntero(string entrada) {
   char digitos[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    
   for (int i = 0; i < entrada.length(); i++) {
        bool es_digito=false;
        for (int j = 0; j < 10; j++) {
            if (entrada[i] == digitos[j]) {
                es_digito=true;
                break; //si ya coincidió con un digito, no se recorre los demás
            }
        }

        if (es_digito==false) {
            cin.clear();
            cin.ignore(1000, '\n'); //limpiamos el buffer
            return false; //si no coincidió con ningun digito, es que es un caracter alfanumerico
        }
    }
    return true;
}



//TRANSFORMAR STRING A ENTERO
int transformarAEntero(string entrada) {
    char digitos[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int entero = 0;

    for (int i = 0; i < entrada.length(); i++) {
        int digito;

        for (int j = 0; j < 10; j++) {
            if (entrada[i] == digitos[j]) {
                digito=j;
                entero = (entero * 10) + digito;
                break; //si ya coincidó con un dígito, no recorre los demás
                
            }
        }

    }

    return entero;
}



//AGREGARLE PUNTOS SUSPENSIVOS A UNA PALABRA
void puntosSuspensivos(string entrada) {
    cout<<entrada;
    for (int i=0; i<3; i++) {
        cout<<". ";
        Sleep(1500);
    }
}


//DARLE COLOR A LA TERMINAL
void cambiarColor(int color) {
     SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


//----------------------------------         OPERATIVOS   --------------------------------------------------
//EQUIPAR OPERATIVO
void equiparOperativo(PilaDefensa* escudos, ColaArsenal* municiones, int tipo, int subtipo) {
    NodoEquipamiento* nuevo = new NodoEquipamiento();
    nuevo->tipo = tipo; 
    nuevo->subtipo = subtipo;

    // Equipar defensas
    if (tipo == 1) { 
        if (subtipo == 1) { // escudo físico
            nuevo->dano = 15; 
        } 
        else if (subtipo == 2) { // escudo Anti-Plasma
            nuevo->dano = 30; 
        } 
        
        // Se agrega como pila
        nuevo->siguiente = escudos->tope;
        escudos->tope = nuevo;
    }


    // Equipar armas
    else {
        if (subtipo == 1) { // laser Estándar
            nuevo->dano = 25; 
        }
        else if (subtipo == 2) { // emp
            nuevo->dano = 50; 
        }
        else if (subtipo == 5) { // racimo
            nuevo->dano = 20; 
        }


        //se agrega el arma como una cola
        if (municiones->frente == NULL) {
            municiones->frente = nuevo;
            municiones->final = nuevo;
        } else {
            municiones->final->siguiente = nuevo;
            municiones->final = nuevo;
        }
    }
}



//MOSTRAR EQUIPAMIENTO DE UN OPERATIVO
void mostrarEquipamiento(Operativo* op) {
    cambiarColor(13);
    cout << "(ESCUDOS) ";
    cambiarColor(15);
    if (op->escudos == NULL || op->escudos->tope == NULL) {
        cambiarColor(13);
        cout << "["; cambiarColor(15); cout<<"Sin escudos"; cambiarColor(13); cout<<"]";
    } else {
        NodoEquipamiento* auxE = op->escudos->tope;
        while (auxE != NULL) {
            string nombreE = "";
            if (auxE->subtipo == 1) nombreE = "Escudo Fisico";
            else if (auxE->subtipo == 2) nombreE = "Escudo Anti-plasma";
            else if (auxE->subtipo == 3) nombreE = "Escudo Espejo";
            cambiarColor(13);
            cout << "["; cambiarColor(15); cout<<nombreE << " | Resistencia: " << auxE->dano; cambiarColor(13); cout<<"]  "; cambiarColor(15);
            auxE = auxE->siguiente;
        }
    }
    cout << endl; 

    cambiarColor(13);
    cout << "(MUNICIONES) ";
    cambiarColor(15);
    if (op->municiones == NULL || op->municiones->frente == NULL) {
        cambiarColor(13);
        cout << "["; cambiarColor(15); cout<<"Sin municiones"; cambiarColor(13); cout<<"]";
    } else {
        NodoEquipamiento* auxA = op->municiones->frente;
        while (auxA != NULL) {
            string nombreM = "";
            if (auxA->subtipo == 1) nombreM = "Laser";
            else if (auxA->subtipo == 2) nombreM = "EMP";
            else if (auxA->subtipo == 3) nombreM = "Troyano";
            else if (auxA->subtipo == 4) nombreM = "Disrupcion";
            else if (auxA->subtipo == 5) nombreM = "Racimo";

            cambiarColor(13);
            cout << "["; cambiarColor(15); cout<<nombreM << " | Dano: " << auxA->dano; cambiarColor(13); cout<<"]  "; cambiarColor(15);
            auxA = auxA->siguiente;
        }
    }
    cout<<endl;
}



//EXISTE UN OPERATIVO CON ESE ID
bool existeOperativo(NodoB4* raiz, int id) {
    bool existe = false;
    NodoB4* actual = raiz;

    while (actual != NULL && existe==false) { //mientras todavia no se haya terminado el arbol y no hayamos encontrado el id
        int i = 0;

        // Buscamos horizontalmente en el nodo actual
        while (i < actual->cuenta && id > actual->ocupantes[i]->ID_Clave) {
            i++;
        }

        
        if (i < actual->cuenta && actual->ocupantes[i]->ID_Clave == id) {
            existe = true;
        } 
        else {
            
            if (actual->esHoja) {
                actual = NULL; // Esto romperá el bucle principal
            } else {
                // Si no es hoja, nos movemos al hijo correspondiente
                actual = actual->hijos[i];
            }
        }
    }

    return existe;
}



// INVOCAR HEROES (AVATARES HISTÓRICOS)
Operativo* invocarHeroe(int id) {
    Operativo* heroe = new Operativo();
    heroe->ID_Clave = id;
    heroe->escudos = new PilaDefensa();
    heroe->municiones = new ColaArsenal();

    if (id == 10) { // Borin 
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico: Borin 'Corazon de Bronce'!" << endl;
        cambiarColor(15);

        heroe->bando = 1;  //neon
        heroe->clase = 1;  //tanque
        heroe->hp_base = 150;

        //Los tanques nacen con 3 escudos fisicos
        for(int i = 0; i < 3; i++) { //tres escudos fisicos
            equiparOperativo(heroe->escudos, heroe->municiones, 1, 1);
        }

        // Aparte, Borin tiene 2 blasts de racimo
        for(int i = 0; i < 2; i++) { //tres escudos fisicos
            equiparOperativo(heroe->escudos, heroe->municiones, 2, 5);
        }
    } 

    else if (id == 20) { // Dra. Emily Carter
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico: Dra. Emily Carter!" << endl;
        cambiarColor(15);

        heroe->bando = 1;  //neon
        heroe->clase = 3;  // Hacker 
        heroe->hp_base = 60;
        
        // los hackers nacen sin escudos

        for(int i = 0; i < 3; i++) { //La Dra. Emily tiene 3 blasts de tipo troyano
            equiparOperativo(heroe->escudos, heroe->municiones, 2, 3);
        }

    } 

    else if (id == 990) { //El asediador
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico:  Gnashrak 'El Asediador'!" << endl;
        cambiarColor(15);
        heroe->bando = 2;  // Omega
        heroe->clase = 2;  // Asesino 
        heroe->hp_base = 100;
        
        equiparOperativo(heroe->escudos, heroe->municiones, 1, 2); //los asesinos nacen con 1 escudo antiplasma

        for(int i = 0; i < 2; i++) { //tiene 2 blasts emp
            equiparOperativo(heroe->escudos, heroe->municiones, 2, 2);
        }
       
        equiparOperativo(heroe->escudos, heroe->municiones, 2, 4); //tiene 1 blast disrupcion
    } 

    else if (id == 880) { // El Alfa / Paciente Cero
        cout<<endl;
        cambiarColor(13);
        cout << "-- Invocaste un Avatar Historico: El Alfa / Paciente Cero!" << endl;
        cambiarColor(15);
        heroe->bando = 2;  // Omega
        heroe->clase = 1;  // Tanque 
        heroe->hp_base = 150;

        //Los tanques nacen con 3 escudos fisicos
        for(int i = 0; i < 3; i++) { //tres escudos fisicos
            equiparOperativo(heroe->escudos, heroe->municiones, 1, 1);
        }

        // 1 Escudo Espejo
        equiparOperativo(heroe->escudos, heroe->municiones, 1, 3); //Aparte, el afla tiene 1 escudo espejo

        //tiene 3 blasts de racimo
        for(int i = 0; i < 3; i++) { 
            equiparOperativo(heroe->escudos, heroe->municiones, 2, 5);
        }
    }
    else {
        heroe=NULL;
    }

    return heroe;
}



//CREAR OPERATIVO
Operativo* crearOperativo(NodoB4* &raiz) {
    cambiarColor(13);
    cout << "\n ---- CREA TU OPERATIVO ---- " << endl;
    cout<<endl;

    int id;
    bool repetir=true; //variable para ayudar a repetir las validaciones
    

    //ID
    while (repetir==true) {
        string id1;
        cambiarColor(13);
        cout << "-> Ingrese el id clave del operativo : "<<endl;
        cambiarColor(4);
        cout<<"! ";
        cambiarColor(8);
        cout<<"Debe ser un numero entero y positivo."<<endl;
        cambiarColor(15);
        cin >> id1;
        cin.ignore(); //limpiar cin

        if (esEntero(id1)==false || id1=="0") { //Validar que sea entero y positivo
            cout<<endl;
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"El id clave de tu operativo ser un numero entero positivo. Intenta de nuevo."<<endl;
            cout<<endl;
            cambiarColor(15);
            system("pause");
            return NULL;

        }
        else {
            id= transformarAEntero(id1);
            repetir=existeOperativo(raiz,id); //Validar que el operativo no exista

            if (repetir==true) {
                cout<<endl;
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"Ya existe un operativo de ID "<<id<<". Intenta de nuevo."<<endl;
                cout<<endl;
                cambiarColor(15);
                system("pause");
                return NULL;
            }
        }
    }

    
    Operativo* nuevo=invocarHeroe(id); //si hay un heroe invocado, se guardará como nuevo operativo

    if (nuevo==NULL) { //si no hubo ningun heroe invocado, se procede a crear un nuevo heroe manualmente
        nuevo = new Operativo();
        nuevo->ID_Clave=id;

        repetir=true;
    
        //BANDO
        while (repetir==true) {
            string bando;
            cout<<endl;
            cambiarColor(13);
            cout <<"-> Selecciona un Bando para tu operativo"<<endl; 
            cout<<"  1. Neon    2. Omega "<<endl;
            cambiarColor(15);
            cin>>bando;
            cin.ignore();

            if (bando=="1") {
                nuevo->bando=1;
                repetir=false;
            }
            else if (bando=="2") {
                nuevo->bando=2;
                repetir=false;
            }
            else {
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"Introduce un bando valido. Intenta de nuevo."<<endl;
                cout<<endl;
            }
        }
    
        repetir=true;
    
    
        //CLASE
        while (repetir==true) {
            //inicializamos los equipos del operativo
            PilaDefensa* escudos = new PilaDefensa();
            ColaArsenal* municiones = new ColaArsenal();
    
            string clase;
            cambiarColor(13);
            cout<<endl;
            cout << "-> Selecciona una Clase para tu operativo"<<endl; 
            cout<<"  1. Tanque     2. Asesino      3. Hacker "<<endl;
            cambiarColor(15);
            cin>>clase;
            cin.ignore();
            
            if (clase=="1") { //los tanques nacen con:
                nuevo->clase=1;
                nuevo->hp_base=150; //150 de hp
    
                for(int i = 0; i < 3; i++) { //tres escudos fisicos
                    equiparOperativo(escudos,municiones, 1, 1);
                }
    
                nuevo->escudos=escudos;
                nuevo->municiones=municiones;
    
                repetir=false;
            }
    
            else if (clase=="2") {//los asesinos nacen con:
                nuevo->clase=2;
                nuevo->hp_base = 100; //100 de hp
                equiparOperativo(escudos, municiones, 1, 2); //1 escudo antiplasma
                
                nuevo->escudos=escudos;
                nuevo->municiones=municiones;
    
                repetir=false;
            }
    
            else if (clase=="3") {//los hackers nacen con:
                nuevo->clase=3;
                nuevo->hp_base=60;
    
                nuevo->escudos=escudos;
                nuevo->municiones=municiones;
    
                repetir=false;
            }
    
            else {
                delete municiones;
                delete escudos; //si no se eligió bien la clase, estos punteros no son necesarios
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"Introduce una clase valida. Intenta de nuevo."<<endl;
                cout<<endl;
            }
        }
    }
    cambiarColor(10);
    cout << "-- Operativo registrado exitosamente." << endl;
    cout<<endl;
    cambiarColor(13); cout << "ID: "; cambiarColor(15); cout<<nuevo->ID_Clave; cambiarColor(13); cout<<" | HP: "; cambiarColor(15); cout<<nuevo->hp_base; cambiarColor(13); cout<<" | Bando: "; cambiarColor(15); cout<< (nuevo->bando == 1 ? "Neon" : "Omega") << endl;
    cout<<endl;
    mostrarEquipamiento(nuevo);
    cambiarColor(15);

    return nuevo;
}


Operativo* actualizarOperativo(Operativo* nuevo) {
    cambiarColor(13);
    cout << "\n ---- ACTUALIZA TU OPERATIVO ---- " << endl;
    cout<<endl;
    bool repetir=true; //variable para ayudar a repetir las validaciones
    
    repetir=true;

    //BANDO
    while (repetir==true) {
        string bando;
        cout<<endl;
        cambiarColor(13);
        cout <<"-> Selecciona un nuevo Bando para tu operativo"<<endl; 
        cout<<"  1. Neon    2. Omega "<<endl;
        cambiarColor(15);
        cin>>bando;
        cin.ignore();

        if (bando=="1") {
            nuevo->bando=1;
            repetir=false;
        }
        else if (bando=="2") {
            nuevo->bando=2;
            repetir=false;
        }
        else {
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"Introduce un bando valido. Intenta de nuevo."<<endl;
            cout<<endl;
        }
    }

    repetir=true;


    //CLASE
    while (repetir==true) {
        string clase;
        cambiarColor(13);
        cout << "\n-> Selecciona una nueva Clase para tu operativo" << endl; 
        cout << "  1. Tanque     2. Asesino      3. Hacker " << endl;
        cambiarColor(15);
        cin >> clase;
        cin.ignore();
        // Se trabaja con la pila de escudos que ya traía el operativo
        // Los nuevos escudos haran push sobre los anteriores
        
        if (clase == "1") { //los tanques nacen con
            nuevo->clase = 1;
            nuevo->hp_base = 150; 

            for(int i = 0; i < 3; i++) { 
                equiparOperativo(nuevo->escudos, nuevo->municiones, 1, 1);
            }
            repetir = false;
        }
        else if (clase == "2") {//los asesinos nacen con:
            nuevo->clase = 2;
            nuevo->hp_base = 100; 
            equiparOperativo(nuevo->escudos, nuevo->municiones, 1, 2); 
            repetir = false;
        }
        else if (clase == "3") { //los hackers nacen con
            nuevo->clase = 3;
            nuevo->hp_base = 60;
            repetir = false;
        }

        else {
            cout<<endl;
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"Introduce una clase valida. Intenta de nuevo."<<endl;
            cout<<endl;
        }
    }
    
    cambiarColor(10);
    cout << "-- Operativo actualizado exitosamente." << endl;
    cout<<endl;
    cambiarColor(13); cout << "ID: "; cambiarColor(15); cout<<nuevo->ID_Clave; cambiarColor(13); cout<<" | HP: "; cambiarColor(15); cout<<nuevo->hp_base; cambiarColor(13); cout<<" | Bando: "; cambiarColor(15); cout<< (nuevo->bando == 1 ? "Neon" : "Omega") << endl;
    cout<<endl;
    mostrarEquipamiento(nuevo);
    cambiarColor(15);

    return nuevo;
}

//----------------------------------         INSERTAR NODOS   --------------------------------------------------
// DIVIDIR NODOS
void splitNodo(NodoB4* padre, int i, NodoB4* lleno) {
    cout<<endl;
    cambiarColor(14);
    cout << "--- Haciendo split en el nodo: [";
    for (int j = 0; j < lleno->cuenta; j++) {
        cout << lleno->ocupantes[j]->ID_Clave << (j < lleno->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");
    cout<<endl;
    cout<<endl;
    cout << "--- El operativo central del split [" << lleno->ocupantes[1]->ID_Clave << "] subira al nivel superior." << endl;

    // creamos al hermano derecho con la misma identidad que el original
    NodoB4* nuevo_hermano = new NodoB4(lleno->esHoja);
    nuevo_hermano->cuenta = 1;

    // el tercer ocupante pasa al nuevo hermano
    nuevo_hermano->ocupantes[0] = lleno->ocupantes[2];
    lleno->ocupantes[2] = NULL;

    // si no es hoja, movemos los hijos de la derecha
    if (lleno->esHoja == false) {
        nuevo_hermano->hijos[0] = lleno->hijos[2];
        nuevo_hermano->hijos[1] = lleno->hijos[3];
        lleno->hijos[2] = NULL;
        lleno->hijos[3] = NULL;
    }

    // el nodo original se queda solo con el primer ocupante
    lleno->cuenta = 1;
    // desplazamos los hijos del padre para insertar el nuevo hermano
    for (int j = padre->cuenta; j >= i + 1; j--) {
        padre->hijos[j + 1] = padre->hijos[j];
    }
    padre->hijos[i + 1] = nuevo_hermano;

    // subimos el ocupante central (índice 1) al padre como divisor
    for (int j = padre->cuenta - 1; j >= i; j--) {
        padre->ocupantes[j + 1] = padre->ocupantes[j];
    }
    padre->ocupantes[i] = lleno->ocupantes[1];
    lleno->ocupantes[1] = NULL; // El central ahora vive en el padre
    padre->cuenta++;

    //split visual
    cout<<endl;
    cout << "--- Split completado: [" << lleno->ocupantes[0]->ID_Clave << "] <--- [" 
         << padre->ocupantes[i]->ID_Clave << "] ---> [" << nuevo_hermano->ocupantes[0]->ID_Clave << "]\n" << endl;
}





//INSERTAR EN UN NODO QUE NO ESTÁ LLENO AUN
void insertarNoLleno(NodoB4* nodo, Operativo* op) {
    int i = nodo->cuenta - 1;

    if (nodo->esHoja) {
        // Desplazamiento para insertar de menor a mayor
        while (i >= 0 && op->ID_Clave < nodo->ocupantes[i]->ID_Clave) {
            nodo->ocupantes[i + 1] = nodo->ocupantes[i];
            i--;
        }
        nodo->ocupantes[i + 1] = op;
        nodo->cuenta++;
    } else {
        // Navegación vertical (se busca el intervalo correcto según el ID)
        while (i >= 0 && op->ID_Clave < nodo->ocupantes[i]->ID_Clave) {
            i--;
        }
        i++;

        // Si el hijo donde vamos a bajar ya tiene 3 ocupantes, lo dividimos primero
        if (nodo->hijos[i]->cuenta == 3) {
            splitNodo(nodo, i, nodo->hijos[i]);
            // Tras el split, el id  puede ser mayor al nuevo divisor que subió
            if (op->ID_Clave > nodo->ocupantes[i]->ID_Clave) {
                i++;
            }
        }
        insertarNoLleno(nodo->hijos[i], op); //recursivo
    }
}



//INSERTAR NODO
void insertarNodoB4(NodoB4* &raiz, Operativo* op) {
    if (raiz == NULL) {
        raiz = new NodoB4(true);
        raiz->ocupantes[0] = op;
        raiz->cuenta = 1;
        return;
    }

    // si la raíz está llena , el árbol crece hacia arriba
    if (raiz->cuenta == 3) {
        NodoB4* nueva_raiz = new NodoB4(false); // La nueva raíz NUNCA es hoja
        nueva_raiz->hijos[0] = raiz;
        
        splitNodo(nueva_raiz, 0, raiz); // Se divide la raíz antigua

        // dcidimos hacia cuál de los dos nuevos hijos bajar
        int i = 0;
        if (nueva_raiz->ocupantes[0]->ID_Clave < op->ID_Clave) {
            i++;
        }
        insertarNoLleno(nueva_raiz->hijos[i], op);
        raiz = nueva_raiz;
    } else {
        insertarNoLleno(raiz, op);
    }
}




//----------------------------------         EXTIRPAR NODOS   --------------------------------------------------
//PEDIR PRESTADO AL HERMANO IZQUIERDO
void prestarDelAnterior(NodoB4* nodo, int idx) {
    NodoB4* hijo = nodo->hijos[idx];
    NodoB4* hermano = nodo->hijos[idx - 1];
    cout<<endl;
    cambiarColor(14); // amarillo
    cout << "--- El nodo [" << hijo->ocupantes[0]->ID_Clave << "] es minimo. Pidiendo prestamo al hermano IZQUIERDO: [";
    NodoB4* izquierdo = nodo->hijos[idx - 1];
    for (int j = 0; j < izquierdo->cuenta; j++) {
        cout << izquierdo->ocupantes[j]->ID_Clave << (j < izquierdo->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");

    // desplazamos todo en el hijo para hacer espacio al nuevo ocupante
    for (int i = hijo->cuenta - 1; i >= 0; i--)
        hijo->ocupantes[i + 1] = hijo->ocupantes[i];

    if (!hijo->esHoja) {
        for (int i = hijo->cuenta; i >= 0; i--)
            hijo->hijos[i + 1] = hijo->hijos[i];
    }

    // el hijo recibe al padre, el padre recibe al último del hermano
    hijo->ocupantes[0] = nodo->ocupantes[idx - 1];
    if (!hijo->esHoja) hijo->hijos[0] = hermano->hijos[hermano->cuenta];

    nodo->ocupantes[idx - 1] = hermano->ocupantes[hermano->cuenta - 1];

    hijo->cuenta++;
    hermano->cuenta--;
}



//PEDIR PRESTADO AL HERMANO DERECHO
void prestarDelSiguiente(NodoB4* nodo, int idx) {
    NodoB4* hijo = nodo->hijos[idx];
    NodoB4* hermano = nodo->hijos[idx + 1];
    cout<<endl;
    cambiarColor(14); // amarillo
    cout << "--- El hijo [" << hijo->ocupantes[0]->ID_Clave << "] es minimo. Pidiendo prestamo al hermano DERECHO: [";
    NodoB4* derecho = nodo->hijos[idx + 1];
    for (int j = 0; j < derecho->cuenta; j++) {
        cout << derecho->ocupantes[j]->ID_Clave << (j < derecho->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");

    // el hijo recibe al padre
    hijo->ocupantes[hijo->cuenta] = nodo->ocupantes[idx];

    if (!hijo->esHoja)
        hijo->hijos[hijo->cuenta + 1] = hermano->hijos[0];

    // el padre recibe al primero del hermano
    nodo->ocupantes[idx] = hermano->ocupantes[0];

    // Desplazamos todo en el hermano hacia la izquierda
    for (int i = 1; i < hermano->cuenta; i++)
        hermano->ocupantes[i - 1] = hermano->ocupantes[i];

    if (!hermano->esHoja) {
        for (int i = 1; i <= hermano->cuenta; i++)
            hermano->hijos[i - 1] = hermano->hijos[i];
    }

    hijo->cuenta++;
    hermano->cuenta--;
}




//FUSIONAR DOS HEMANOS, SI NINGUNO TIENE ELEMENTOS DE SOBRA
void fusionarNodos(NodoB4* nodo, int idx) {
    cambiarColor(12); 
    NodoB4* hijo = nodo->hijos[idx];
    NodoB4* hermano = nodo->hijos[idx + 1];
    cout<<endl;
    cout << "--- ! Estaciones en limite minimo. Fusionando [";
    for (int j = 0; j < hijo->cuenta; j++) {
        cout << hijo->ocupantes[j]->ID_Clave << (j < hijo->cuenta - 1 ? " | " : "");
    }
    cout << "] con [";
    for (int j = 0; j < hermano->cuenta; j++) {
        cout << hermano->ocupantes[j]->ID_Clave << (j < hermano->cuenta - 1 ? " | " : "");
    }
    puntosSuspensivos("]");

    // baajamos al padre al nodo hijo
    hijo->ocupantes[hijo->cuenta] = nodo->ocupantes[idx];

    // copiamos los ocupantes del hermano al hijo
    for (int i = 0; i < hermano->cuenta; i++)
        hijo->ocupantes[i + hijo->cuenta + 1] = hermano->ocupantes[i];

    if (!hijo->esHoja) {
        for (int i = 0; i <= hermano->cuenta; i++)
            hijo->hijos[i + hijo->cuenta + 1] = hermano->hijos[i];
    }

    // desplazamos elementos en el padre para llenar el hueco del que bajó
    for (int i = idx + 1; i < nodo->cuenta; i++)
        nodo->ocupantes[i - 1] = nodo->ocupantes[i];

    for (int i = idx + 2; i <= nodo->cuenta; i++)
        nodo->hijos[i - 1] = nodo->hijos[i];

    hijo->cuenta += hermano->cuenta + 1;
    nodo->cuenta--;

    delete hermano;
}



//QUITAR EN ENLACE DEL NODO A BORRAR SIN BORRAR SUS DATOS
void quitarReferenciaEnHoja(NodoB4* nodo, int id) {
    if (!nodo->esHoja) {
        // si no es hoja, seguimos bajando por el camino mas a la izquierda
        quitarReferenciaEnHoja(nodo->hijos[0], id);
    } else {
        // buscamos la posicion del id en la hoja
        int i = 0;
        while (i < nodo->cuenta && nodo->ocupantes[i]->ID_Clave != id) {
            i++;
        }
        // desplazamos los elementos para eliminar el id de la lista
        for (; i < nodo->cuenta - 1; i++) {
            nodo->ocupantes[i] = nodo->ocupantes[i+1];
        }
        // bajamos la cuenta del nodo
        nodo->cuenta--;
    }
}


//ELIMINAR EQUIPAMIENTO

void eliminarEquipamiento(Operativo* op) {

    // borrrar escudos

    if (op->escudos != NULL) {

        NodoEquipamiento* actual = op->escudos->tope;

        while (actual != NULL) {

            NodoEquipamiento* aux = actual;

            actual = actual->siguiente;

            delete aux; // Borra el nodo de equipamiento

        }

        delete op->escudos; // Borra la estructura de la pila

    }



    //borrar municiones

    if (op->municiones != NULL) {

        NodoEquipamiento* actual = op->municiones->frente;

        while (actual != NULL) {

            NodoEquipamiento* aux = actual;

            actual = actual->siguiente;

            delete aux; // Borra el nodo de equipamiento

        }

        delete op->municiones; // Borra la estructura de la cola

    }
    //borrar operativo
    delete op;
}



//ELIMINAR NODOS RECURSIVAMENTE
void eliminarRecursivo(NodoB4* nodo, int id) {
    int idx = 0;
    // buscar posicion
    while (idx < nodo->cuenta && id > nodo->ocupantes[idx]->ID_Clave) {
        idx++;
    }

    // caso 1: id encontrado en este nodo
    if (idx < nodo->cuenta && nodo->ocupantes[idx]->ID_Clave == id) {
        if (nodo->esHoja) {
            // borrar memoria y extraer de hoja
            Operativo* aBorrar = nodo->ocupantes[idx];
            eliminarEquipamiento(aBorrar); 
            
            for (int i = idx + 1; i < nodo->cuenta; i++) {
                nodo->ocupantes[i - 1] = nodo->ocupantes[i];
            }
            nodo->cuenta--;
        } 
        else {
            // nodo interno: asegurar que el hijo del sucesor sea estable
            NodoB4* hijoDer = nodo->hijos[idx + 1];
            if (hijoDer->cuenta == 1) {
                // balancear hijo derecho antes de buscar sucesor
                // prestamo del izquierdo (idx)
                if (nodo->hijos[idx]->cuenta > 1) {
                    prestarDelAnterior(nodo, idx + 1);
                } 
                // prestamo del derecho (idx + 2) solo si existe
                else if (idx + 1 < nodo->cuenta && nodo->hijos[idx + 2]->cuenta > 1) {
                    prestarDelSiguiente(nodo, idx + 1);
                } 
                // si no hay prestamo, fusionar
                else {
                    if (idx + 1 <= nodo->cuenta) {
                        fusionarNodos(nodo, idx);
                        // tras fusion, el sucesor ahora esta en el nodo fusionado
                    }
                }
            }

            // buscar sucesor tras balanceo
            NodoB4* hijoSucesor = nodo->hijos[idx + 1];
            while (!hijoSucesor->esHoja) hijoSucesor = hijoSucesor->hijos[0];
            
            // reemplazar dato y limpiar memoria del original
            eliminarEquipamiento(nodo->ocupantes[idx]);
            Operativo* sucesor = hijoSucesor->ocupantes[0];
            nodo->ocupantes[idx] = sucesor;
            
            // quitar referencia en hoja sin borrar datos
            quitarReferenciaEnHoja(nodo->hijos[idx + 1], sucesor->ID_Clave);
        }
    } 
    // caso 2: id no esta aqui, bajar
    else {
        if (nodo->esHoja) return;

        // seguro de vida para el descenso
        if (nodo->hijos[idx]->cuenta == 1) {
            if (idx > 0 && nodo->hijos[idx - 1]->cuenta > 1) {
                prestarDelAnterior(nodo, idx);
            }
            else if (idx < nodo->cuenta && nodo->hijos[idx + 1]->cuenta > 1) {
                prestarDelSiguiente(nodo, idx);
            }
            else {
                if (idx < nodo->cuenta) {
                    fusionarNodos(nodo, idx);
                } else {
                    fusionarNodos(nodo, idx - 1);
                    idx--; // corregir posicion por desplazamiento
                }
            }
        }
        eliminarRecursivo(nodo->hijos[idx], id);
    }
}



//ELIMINAR NODOS DESDE LA RAIZ
void eliminarNodoB4(NodoB4* &raiz, int id) {

    // llamar a la funcion recursiva principal
    eliminarRecursivo(raiz, id);

    // si la raiz se quedo sin llaves, el arbol reduce su altura
    if (raiz->cuenta == 0) {
        NodoB4* temp = raiz;
        if (raiz->esHoja) {
            // el arbol quedo totalmente vacio
            raiz = NULL;
        } else {
            // el primer hijo sube a ser la nueva raiz
            raiz = raiz->hijos[0];
        }
        delete temp;
    }
}


//DESTRUIR TODO EL ARBOL
void destruirArbol(NodoB4* nodo) {
    if (nodo == NULL) return;
    if (!nodo->esHoja) {
        for (int i = 0; i <= nodo->cuenta; i++) 
            destruirArbol(nodo->hijos[i]);
    }
    for (int i = 0; i < nodo->cuenta; i++) 
        eliminarEquipamiento(nodo->ocupantes[i]);
    delete nodo;
}



//----------------------------------         MOSTRAR NODOS   ---------------------------------------------------
int calcularAlturaVertical(NodoB4* nodo) {
    if (nodo == NULL) return 0;
    if (nodo->esHoja) return 1; // Una hoja solo ocupa su propia línea

    int alturaTotal = 0;
    for (int i = 0; i <= nodo->cuenta; i++) {
        // Sumamos la altura que requiere cada hijo más un espacio de separación
        alturaTotal += calcularAlturaVertical(nodo->hijos[i]);
    }
    // Añadimos espacios entre los hijos (cuenta de hijos)
    return alturaTotal + (nodo->cuenta); 
}



//CONVIERTE EL ARBOL EN UNA MATRIZ PARA FACILITAR SU IMPRESIÓN EN CONSOLA
void mapearArbol(NodoB4* nodo, int x, int y, bool esRaiz = false) {
    if (nodo == NULL || y < 0 || y >= FILAS || x >= COLSMATRIZ) return;

    // formatear el contenido del nodo como [id|id]
    string s = "[";
    for (int i = 0; i < nodo->cuenta; i++) {
        s += to_string(nodo->ocupantes[i]->ID_Clave) + (i < nodo->cuenta - 1 ? "|" : "");
    }
    s += "]";

    // dibujar el nodo en la matriz
    for (int i = 0; i < s.length() && (x + i) < COLSMATRIZ; i++) {
        lienzo[y][x + i] = s[i];
        colores[y][x + i] = esRaiz ? 14 : 15; // amarillo para raiz, blanco para el resto
    }

    // si no es hoja, calcular posiciones y dibujar conectores
    if (!nodo->esHoja) {
        int n = nodo->cuenta;
        int alturaTotalHijos = calcularAlturaVertical(nodo);
        int yActual = y - (alturaTotalHijos / 2);

        int yPrimero = -1;
        int yUltimo = -1;

        for (int i = n; i >= 0; i--) {
            int alturaHijo = calcularAlturaVertical(nodo->hijos[i]);
            int yHijo = yActual + (alturaHijo / 2);

            if (i == n) yPrimero = yHijo;
            yUltimo = yHijo;

            // dibujar la linea horizontal hacia el hijo
            for (int j = x + s.length() + 1; j < x + 12; j++) {
                if (j < COLSMATRIZ) {
                    lienzo[yHijo][j] = '-'; // marcador para linea horizontal
                    colores[yHijo][j] = 8;
                }
            }

            // colocar el conector correspondiente (codos o t)
            if (i == n) lienzo[yHijo][x + s.length()] = 'r'; // marcador para ┌
            else if (i == 0) lienzo[yHijo][x + s.length()] = 'L'; // marcador para └
            else lienzo[yHijo][x + s.length()] = 'T'; // marcador para ├
            
            colores[yHijo][x + s.length()] = 8;

            // llamada recursiva para el siguiente nivel
            mapearArbol(nodo->hijos[i], x + 12, yHijo, false);
            yActual += alturaHijo + 1;
        }

        // dibujar la linea vertical que une todos los hijos
        for (int i = yPrimero + 1; i < yUltimo; i++) {
            if (lienzo[i][x + s.length()] == ' ') {
                lienzo[i][x + s.length()] = 'v'; // marcador para │
                colores[i][x + s.length()] = 8;
            }
        }
    }
}



//----------------------------------         BUSCAR NODOS   ---------------------------------------------------
void buscarRuta(NodoB4* actual, int id) {
    // Mostrar la estación actual 
    cout << "[";
    for (int j = 0; j < actual->cuenta; j++) {
        cout << actual->ocupantes[j]->ID_Clave;
        if (j < actual->cuenta - 1) cout << " | ";
    }
    cout << "]";

    // buscar la posición del ID o el índice del hijo por donde bajar
    int i = 0;
    while (i < actual->cuenta && id > actual->ocupantes[i]->ID_Clave) {
        i++;
    }

    // si el ID está en el nodo actual
    if (i < actual->cuenta && id == actual->ocupantes[i]->ID_Clave) {
        cambiarColor(10);
        cout << " <- Operativo localizado!" << endl;
        bool repetir=true;
        string opcion;
        while (repetir==true) {
            cambiarColor(13);
            cout<<"--> Deseas actualizar a este operativo? (S/N) "<<endl;
            cambiarColor(15);
            cin>>opcion;

            if ((opcion=="s")||(opcion=="S")) {
                actualizarOperativo(actual->ocupantes[i]);
                repetir=false;
            }
            else if ((opcion=="n")||(opcion=="N")) {
                repetir=false;
            }
            else {
                cout<<endl;
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"Introduce una opcion valida. Intenta de nuevo."<<endl;
                cout<<endl;
            }

        }
        return;

    }

    // si el ID no está y llegamos a una hoja (No existe)
    if (actual->esHoja) {
        cout << " -> [ Fin de ruta: ID no encontrado ]" << endl;
        return;
    }

    // Seguir bajando por el árbol
    cout << " -> ";
    buscarRuta(actual->hijos[i], id);
}



//----------------------------------         OPCIONES MENU   ---------------------------------------------------
//OPCION INSERTAR
void opcionInsertar(NodoB4* &raiz) {
    Operativo* nuevo_operativo= crearOperativo(raiz);
    cout<<endl;
    if (nuevo_operativo!=NULL) { //si se pudo crear el operativo
        cambiarColor(13);
        puntosSuspensivos("Insertando operativo creado");
        cout<<endl;
    
        insertarNodoB4(raiz,nuevo_operativo);
    
        cambiarColor(10);
        cout<<"-- Fue insertado con exito!"<<endl;
        cambiarColor(15);
        system("pause");
    }

}



//OPCION ELIMINAR
void opcionExtirpar(NodoB4* &raiz) {
    int id;
    bool repetir=true;
    while (repetir==true) {
        string id1;
        cout<<endl;
        cambiarColor(13);
        cout << "-> Ingrese el id clave del operativo que desea eliminar: "<<endl;
        cambiarColor(15);
        cin >> id1;
        cin.ignore(); //limpiar cin

        if (esEntero(id1)==false || id1=="0") { //Validar que sea entero y positivo
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"El id clave del operativo ser un numero entero positivo. Intenta de nuevo."<<endl;
            cambiarColor(15);
            system("pause");
            return;

        }
        else {
            id= transformarAEntero(id1);
            repetir=existeOperativo(raiz,id); //Validar que el operativo no exista

            if (repetir==false) {
                cout<<endl;
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"No existe un operativo con ID "<<id<<". Intenta de nuevo."<<endl;
                cout<<endl;
                cambiarColor(15);
                system("pause");
            }
            else {
                cout<<endl;
                cambiarColor(13);
                puntosSuspensivos("-- Eliminando operativo");
                eliminarNodoB4(raiz,id);
                cout<<endl;
                cambiarColor(10);
                cout<<"--El operativo fue eliminado con exito"<<endl;
                cambiarColor(15);
                system("pause");
                repetir=false;
            }
        }
    }

}




//OPCION BUSCAR RUTA
void opcionBuscar(NodoB4* &raiz) {
    int id;
    bool repetir=true;
    while (repetir==true) {
        string id1;
        cout<<endl;
        cambiarColor(13);
        cout << "-> Ingrese el id clave del operativo que desea buscar su ruta de acceso: "<<endl;
        cambiarColor(15);
        cin >> id1;
        cin.ignore(); //limpiar cin

        if (esEntero(id1)==false || id1=="0") { //Validar que sea entero y positivo
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"El id clave del operativo debe ser un numero entero positivo. Intenta de nuevo."<<endl;
            cambiarColor(15);
            system("pause");
            return;

        }
        else {
            id= transformarAEntero(id1);
            repetir=existeOperativo(raiz,id); //Validar que el operativo no exista

            if (repetir==false) {
                cout<<endl;
                cambiarColor(4);
                cout<<"! ERROR: ";
                cambiarColor(7);
                cout<<"No existe un operativo con ID "<<id<<". Intenta de nuevo."<<endl;
                cout<<endl; 
                cambiarColor(15);
                system("pause");

            }
            else {
                cambiarColor(13);
                puntosSuspensivos("-- Buscando ruta de acceso");
                cambiarColor(15);
                cout<<endl;
                buscarRuta(raiz,id);
                cout<<endl;
                cambiarColor(15);
                system("pause");
                repetir=false;
            }
        }
    }

}



//IMPRIMIR EL ARBOL COMPLETO
void opcionMostrar(NodoB4* raiz) {
    cambiarColor(10);
    cout << "           &&& &&  & &&" << endl;
    cout << "      && &\\/&\\|& ()|/ @, &&" << endl;
    cout << "      &\\/(/&/&||/& /_/)_&/_&" << endl;
    cout << "   &() &\\/&|()|/&\\/ '%\" & ()" << endl;
    cout << "  &_\\_&&_\\ | & |&&/&__%_/_& &&" << endl;
    cout << "&&   && & &| &| /& & % ()& /&&" << endl;
    cout << " ()&_---()&\\&\\|&&-&&--%---()~" << endl;
    cambiarColor(6);
    cout << "     &&     \\|||" << endl;
    cout << "             |||" << endl;
    cout << "             |||" << endl;
    cout << "             |||" << endl;
    cout << "       , -=-~  .-^- _" << endl;
    
    cout<<endl;
    cout<<endl;

    cambiarColor(15);
    if (raiz == NULL) {
        cout << "      [ El sistema esta vacio ]" << endl;
    } else {
        
        // limpiar el lienzo y la matriz de colores antes de empezar
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLSMATRIZ; j++) {
                lienzo[i][j] = ' ';
                colores[i][j] = 7;
            }
        }

        if (raiz == NULL) {
            cambiarColor(15);
            cout << "      [ El sistema de auditoria no detecta operativos ]" << endl;
        } else {
            // mapear el arbol comenzando desde el centro vertical del lienzo
            mapearArbol(raiz, 2, FILAS / 2, true);

            // renderizar el lienzo a la consola
            for (int i = 0; i < FILAS; i++) {
                bool filaVacia = true;
                for (int j = 0; j < COLSMATRIZ; j++) {
                    if (lienzo[i][j] != ' ') filaVacia = false;
                }

                if (!filaVacia) {
                    for (int j = 0; j < COLSMATRIZ; j++) {
                        cambiarColor(colores[i][j]);
                        
                        // switch para convertir marcadores en conectores utf-8
                        if (lienzo[i][j] == 'r') cout << "┌";
                        else if (lienzo[i][j] == 'L') cout << "└";
                        else if (lienzo[i][j] == 'T') cout << "├";
                        else if (lienzo[i][j] == 'v') cout << "│";
                        else if (lienzo[i][j] == '-') cout << "─";
                        else cout << lienzo[i][j];
                    }
                    cout << endl;
                }
            }
        }
    }


    cout<<endl;
    cout<<endl;
    cambiarColor(15);
    system("pause");
}



//-----------------------------------------------------------------------------------------------------------
//----------------------------------     PROGRAMA PRINCIPAL      --------------------------------------------
//-----------------------------------------------------------------------------------------------------------
int main() {
    NodoB4* raiz=NULL;

    bool repetir=true;
    while (repetir==true) {
        system("cls"); //limpiar pantalla
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8); //para que se imprima bien el ascii art

        cambiarColor(14);
        cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
        cout << "⠀⠀⠀⠀⠀⠈⣦⣀⠀⣰⣧⢀⣴⡇⠀⠀⢸⣦⡀⣼⣆⠀⣀⣴⠁⠀⠀⠀⠀⠀" << endl;

        cambiarColor(12);
        cout << "⠀⠀⠀⠀⠰⣤⣜⣿⣿⣿⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⣿⣿⣿⣣⣤⠆⠀⠀⠀⠀" << endl;
        cout << "⠀⠀⠀⠀⢀⣹⣿⣿⠀";
        cambiarColor(9); cout << "⣤⣤⣤⡄⢠⣤⣤⡄⢠⣤⣤⣤";
        cambiarColor(12); cout << "⠀⣿⣿⣏⡀⠀⠀⠀⠀" << endl;

        cambiarColor(9);
        cout << "⠀⠀⠐⠚⠛⠛⠻⢿⣀⣿⣿⣿⣧⣼⣿⣿⣧⣼⣿⣿⣿⣀⡿⠟⠛⠛⠓⠂⠀⠀" << endl;
        cout << "⠀⠀⠀⠀⠀⠀⢠⡟⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⢻⡄⠀⠀⠀⠀⠀⠀" << endl;
        cout << "⠀⠀⠀⡀⠀⢀⣿⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣿⡀⠀⢀⠀⠀⠀" << endl;
        cout << "⠀⠐⢿⡿⠗⠊⢁⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣀⡈⠑⠺⢿⡿⠂⠀" << endl;
        cout << "⠀⠀⠀⠀⠺⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡿⠗⠀⠀⠀⠀" << endl;

        cout << "⠀⠀⢸⣿⢷⣦⣌⡙⠛⠿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠛⢋⣡⣴⡾⣿⡇⠀⠀" << endl;
        cout << "⠀⠀⣿⠇⠀⠀⠈⢹⣷⣦⠀";
        cambiarColor(8); cout << "⣤⣤⣤⣤⣤⣤⣤⣤";
        cambiarColor(9); cout << "⠀⣴⣾⡏⠁⠀⠀⠸⣿⠀⠀" << endl;
        cout << "⠀⠀⣿⣶⣶⣶⣶⣾⣿⡿⠀";
        cambiarColor(8); cout << "⠛⠛⠛⠛⠛⠛⠛⠛";
        cambiarColor(9); cout << "⠀⢿⣿⣷⣶⣶⣶⣶⣿⠀⠀" << endl;
        cambiarColor(8);
        cout << "⠀⠀⢹⣷⣤⣤⣤⣼⠟⢡⣾⣿⣿⣿⣿⣿⣿⣿⣿⣷⡌⠻⣧⣤⣤⣤⣾⡏⠀⠀" << endl;
        cout << "⠀⠀⢰⣶⣶⣶⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣶⣶⣶⡆⠀⠀" << endl;
        cout << "⠀⠀⠈⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⠁⠀⠀" << endl;

        cambiarColor(13);
        cout<<endl;
    
        cout << "\n=========================================" << endl;
        cout << "         CENTRO DE MANDO YGGDRASIL        " << endl;
        cout << "==========================================" << endl;
        cout<<endl;
        cout << "1.-";
        cambiarColor(15);
        cout<<" Insercion Operativo" << endl;
        cambiarColor(13);
        cout << "2.-";
        cambiarColor(15);
        cout<<" Extirpacion Operativo" << endl;
        cambiarColor(13);
        cout << "3.-";
        cambiarColor(15);
        cout<<" Inteligencia de Ruta" << endl;
        cambiarColor(13);
        cout << "4.-";
        cambiarColor(15);
        cout<<" Auditoria de Operativos (Ver Arbol)" << endl;
        cambiarColor(13);
        cout << "5.-";
        cambiarColor(15);
        cout<<" Salir" << endl;
        cambiarColor(13);
        cout<<endl;
        cout << "-> Seleccione una opcion: ";
        string opcion;
        cambiarColor(15);
        cin>>opcion;
        cin.ignore();
    
        if (opcion=="1") {
            opcionInsertar(raiz);
        }
        else if (opcion=="2") {
            opcionExtirpar(raiz);
        }
        else if (opcion=="3") {
            opcionBuscar(raiz);
        }
        else if (opcion=="4") {
            cout<<endl;
            opcionMostrar(raiz);
    
        }
        else if (opcion=="5") {
            cambiarColor(13);
            puntosSuspensivos("Destruyendo sistema");
            cout<<"Nos vemos pronto. Gracias por jugar";
            destruirArbol(raiz);//se libera toda la memoria
            repetir=false;
        }
        else {
            cout<<endl;
            cambiarColor(4);
            cout<<"! ERROR: ";
            cambiarColor(7);
            cout<<"Ingrese una opcion del menu";
            cout<<endl; 
            system("pause");
        }

    }

    return 0;
}