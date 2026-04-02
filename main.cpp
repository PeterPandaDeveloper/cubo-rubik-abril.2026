#include "Algorithm.h"
#include "Rubik.h"
#include "PrettyPrint.h"

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <set>

#ifdef _WIN32
    #include <direct.h>
#else
    #include <sys/stat.h>
#endif

using namespace std;

// --- BASE DE DATOS DE LORE (Datos Curiosos - 15% Probabilidad) ---
vector<string> datosCuriosos = {
    "Virge tiene (o tuvo, segun como se mire) ocho hermanas y ni un solo hermano.",
    "Jessamine Noodle se enamoro de Eldoon cuando este, mediante entregas a domicilio, le llevo tazones de fideos mientras ella estaba enferma.",
    "Aproximadamente hay un total de 6 personajes olvidados que ya no son canonicos (NO DIRE CUALES SON).",
    "Libero es alergico al polvo y al polen; esto ultimo lo comparte con Pisciero.",
    "Aunque Hans sea el mas aguerrido en combate, el mas fuerte de los hermanos es Garret.",
    "Alexey cambia de posicion para dormir unas 11 veces por noche.",
    "A Don Zaloog no le falta un ojo; usa un parche para verse mas fiero (aunque el asegura que le ayuda a no ser emboscado en lugares oscuros).",
    "Los GrimAlKiNes fueron fundados por el padre de Racoon, un explorador que nombro mal a su hijo porque creyo que 'racoon' significaba cool.",
    "Capillin duerme con los ojos abiertos y con un arma a menos de un metro de distancia.",
    "Los Dekubaras mas jovenes le temen a los caracoles y algunos adoptan bichos palo como mascotas.",
    "Grog es el personaje con mayor musculatura en todo el cuerpo, mientras que Hans se salta el dia de piernas.",
    "Ophran Animates es el atlantiano mas longevo: vivio 432 anos y murio en circunstancias desconocidas.",
    "Por costumbre, los draconidos llaman 'padre' a los dragones primordiales.",
    "Durante la epoca del Muro (Muralia ahora se llama asi porque yo lo digo), Lucas y sus discipulos eran los unicos magos.",
    "La fruta favorita de Hyalara es el mango; la de Nayen es el kiwi.",
    "San Jao practica el origami y hasta usa hojas de loto para sus creaciones.",
    "Baxter es tan solicitado en Alleos que tuvo que empezar a cobrar por hablar con el, solo para evitar la saturacion de gente.",
    "Los Ciraxia no atacan a nadie durante el cumpleanos de su reina.",
    "Aragog, sus ascendientes y descendientes caen en la categoria de 'terror terrestre'.",
    "Los ligamentos de Cooper de una atlantiana hembra son mas firmes que los humanos (esto incluye a los mestizos).",
    "Los goblins sin nombre tienen una esperanza de vida de apenas 15 anos.",
    "Fanger es un lobo huargo con gigantismo. Esto no solo hace que coma el triple, sino que le permite ser usado como montura y blandir armas.",
    "Tauros Lee odia la pina, salvo en las bebidas alcoholicas que la incluyan.",
    "Lethalbo IV fue el unico lider del clan Tauren que nunca mato a nadie.",
    "Jack consigue armas y armaduras para la monstroteca gracias a una extrana suerte (o mala suerte) que lo hace tropezar constantemente con cadaveres.",
    "Caum conoce mas de 1000 bailes.",
    "Cuauhtemoc, ademas de haber sido explorador, guerrero, capitan, general, cantante, actor porno, soldado y emperador, fue medico de combate.",
    "Gem-isis a veces le pinta las unas a Capricornius.",
    "En una ocasion, Escarpio paso tanto tiempo en una cueva que al salir y experimentar la luz del sol casi se vuelve polvo.",
    "Nadila es una de las mujeres con la cintura mas fina.",
    "Algunos dicen que Sergitarius puede rotar su torso 360 grados debido a su maestria en tiro con arco a caballo.",
    "Uno de los hobbies de Lucien es farmear aura y mirar al este.",
    "Aquaristo ha aprendido mas de 40 habilidades inutiles, entre ellas dibujar un circulo perfecto.",
    "¿Como Canceles ve con algo tapandole los ojos? Siempre cambia la respuesta, la de hoy es que su padre es Daredevil.",
    "Canonicamente, North estaba a una hora de caminata de donde hicieron la gran muralla (aka el Muro de Berlin).",
    "La cicatriz que Arisco tiene en la cara se la hizo Lucas al conocerlo.",
    "La comida favorita de Leonidas es el filete en su punto y la que menos le gusta es la langosta.",
    "Amber no conocio a sus padres; no obstante, debido a su fisiologia, es descendiente de Azumarian.",
    "Canonicamente, Cuauhtemoc puede bailar muy bien.",
    "Nayen es mayor que Garret por 5 anos, Garret es menor que Tauros Lee, y Tauros Lee nacio en otra realidad... espera, me perdi. ¿Que acertijo iba a decir?",
    "Plomia pasa dos horas puliendo sus cuernos, y solo deja que los toquen sus amigos."
};

// --- BASE DE DATOS DE MENSAJES RAROS (5% Probabilidad) ---
vector<string> mensajesRaros = {
    "La Ira del Mar amo cada segundo de su combate en el faro azul.",
    "Tissandra Carnavelle mide 1.57 m, aun asi es lo suficientemente fuerte para pelear a puno limpio contra un Tauren.",
    "Lucas, durante su pelea en la replica del lugar conocido como 'Las Cuatro Esquinas', uso un conjuro recien elaborado.",
    "El reino de Zacarias en el infierno (Nether) esta combinado con el reino diezmado de Crisol.",
    "Cuando H. Cortez se acercaba a lo que posteriormente descubriria como Mexico, una luz lo envolvio a el y a su gente; lo demas es historia.",
    "Wesnal es un continente dividido en dos paises: Glatux y Biqal.",
    "Originalmente la idea para Yo Pajaro y Revali era que fue un nino con el que experimentaron para crear una bioarma a manos de los Escorpiones Oscuros (tras preguntarme que clase de droga consumi, decidi descartar la idea y darle otro lore), solo dire: 'terror aereo'.",
    "El balance de aire, agua y tierra es muy importante, es mas, la regla de tres es muy usada.",
    "Si los planetas son magia condensada por milenios de los dioses dragones, ¿que son los astros? Una combinacion de magia residual de ellos y de heroes olvidados. Por esto, los astros no poseen evolucion, pero los planetas si pueden crecer mas.",
    "¿Piedras del infinito en Inzania? NO, no, no, no... ahora se llaman ecos de ONITSED. ¿Que quien es ONITSED? HAZ TUS DEBERES.",
    "¿Te acuerdas de Iagu? ¿No? Eh bueno... chao.",
    "De Ares a Crackdown hay un lapso de tiempo de 7 anos, 3 meses y 20 dias. En este tiempo todo Wesnal se puso patas arriba.",
    "Esto es algo que aclaro casi siempre, pero el manga (ex ore ad calum) es canon en un 80%. Es decir que lo que hay escrito son testimonios de testigos; la verdad son los jefes y eventos de los que puedes ver sus marcas. ¿Pero que es mentira?",
    "Lemuria, Lemuria... bueno, digamos que existieron dos: una que no conocen y otra que tiene atlantes zombies. La ultima impidio que el mar de todo Wesnal tenga paz."
};

// --- PREMIOS DE PRECISION (Lore Profundo) ---
vector<string> mensajesEspeciales = {
    "Wynara PiedrAguda:\n\nMi miedo crece cada dia. Siento que mi senor marido me esta siendo infiel. Ultimamente es muy evasivo; lo he visto escabullirse de la casa y, a veces, a primera hora de la manana ya no esta. Cuando le pregunto a donde fue, me dice que estuvo en la forja 'El Coloso en Llamas'. Sin embargo, hable con Urkar Than, el maese forjador, y me aseguro que no lo ha visto por alli.\nNo tengo pruebas, no puedo confrontarlo. Supongo que deberia estar agradecida de que un noble me haya escogido como su mujer, siendo yo quien soy. Pero, como cabeza de la casa TiroSeguro, el deberia avergonzarse. Es cierto que aun no he podido darle descendencia, y me entristece en el alma pensar que busca en otro lecho lo que yo no le he dado. Ruego a los dioses que todo esto sea solo mi imaginacion.",
    "Sherlock Murik II:\n\nNorth. Un reino salido de la nada. El crisol de mi patria tiembla a mi andar; mis elefantes acorazados estan listos, mis hombres aguardan, mis huestes claman sangre. Pero no puedo atacar aun. Ese reino ha crecido tanto que, por primera vez, saboreo el amargo temor a la derrota.\nComo un zorro, debere esperar en las sombras. El rey cometera un error y, cuando lo haga, me lanzare directo a su yugular. No lo soltare. Sueno con mis bestias derribando los muros de su castillo, arrasando las puertas de su palacio, solo para poder arrancarle la corona a su cadaver. Pero debo ser paciente. La oferta de ese tal Lord N. se hace mas jugosa cada dia. Promete darme el poder para aniquilar al rey y a sus principes, pero sus condiciones... son demasiado altas. No cedere todavia. Esperare. Al fin y al cabo, nadie tiene suerte para siempre.",
    "Caum:\n\n'Dejo de hablar'. Eso fue lo que dijo Xaum. Si el Gran Arbol se ha detenido, significa que ha muerto sin nombrar a un sucesor. Todos nos miramos, el miedo echando raices en nosotros. Zaum dio un paso al frente: 'Debemos empezar con el rito generacional. Como el mayor, ofrezco mi cuerpo'.\nSabiamos lo que significaba. Nos dispusimos a enterrarlo al lado del tronco inerte. Ojala hubiera sido yo el enterrado... porque ese fue el ultimo dia que vi a mis hermanos. El cielo se oscurecio. Inmensas bandadas de pajaros monstruosos se apoderaron de las copas, batiendo sus alas y provocando huracanes que nos arrancaban del suelo. Hicieron sus nidos profanos con nuestra tierra y nuestra roca. Y alli, bajo todo ese caos, estaba la semilla de Zaum. Inconsciente. Esperando crecer y madurar. ¿Quien quedo para cuidarlo? Todos cayeron. Solo yo sigo despierto.",
    "Lucien:\n\nHa pasado casi un ano desde que los perdi. Finalmente la prensa dejo de acosarme; los ecos de la explosion del laboratorio se han apagado en las calles, pero no en mi cabeza. El servicio intervino, la gente se asusto. Ahora estoy solo.\nDespedi a todos. Me encerre en esta mansion. La vista hacia la ciudad es tan triste... puedo sentir sus miradas sobre mi nuca, esperando que haga algo. He apagado todas las luces. De dia y de noche, esta casa parece el esqueleto de un fantasma, con las paredes agrietadas por la explosion y ese enorme agujero en el techo por donde se cuela la lluvia. Nadie vendra a ver que pasa; el dueno no acepta visitas. Pero no me rendire. Debo recuperarlos. Tal vez la alta sociedad diga que no soy tan brillante como Yindosh o Anthon, pero, maldita sea, sigo siendo un cientifico. Encontrare la forma de traerlos de vuelta."
};

// --- VARIABLES DE PERSISTENCIA ---
set<int> datosDesbloqueados;
set<int> rarosDesbloqueados;
bool mensajeFinalMostrado = false;

void crearCarpetaPremios() {
#ifdef _WIN32
    _mkdir("premios");
#else
    mkdir("premios", 0777);
#endif
}

void guardarProgreso() {
    crearCarpetaPremios();
    ofstream out("premios/progreso_lore.dat");
    if(out.is_open()) {
        out << mensajeFinalMostrado << "\n";
        for(int i : datosDesbloqueados) out << i << " ";
        out << "\n";
        for(int i : rarosDesbloqueados) out << i << " ";
        out << "\n";
        out.close();
    }
}

void cargarProgreso() {
    ifstream in("premios/progreso_lore.dat");
    if(in.is_open()) {
        in >> mensajeFinalMostrado;
        string line;
        getline(in, line); 
        
        getline(in, line);
        stringstream ss1(line);
        int val;
        while(ss1 >> val) datosDesbloqueados.insert(val);
        
        getline(in, line);
        stringstream ss2(line);
        while(ss2 >> val) rarosDesbloqueados.insert(val);
        
        in.close();
    }
}

// --- SISTEMA DE POP-UPS ---
void mostrarPopup(string titulo, string mensaje) {
    cout << "\n\e[38;5;226m"; 
    cout << " +--------------------------------------------------+\n";
    cout << " | [" << titulo << "]\n";
    cout << " +--------------------------------------------------+\n";
    cout << " " << mensaje << "\n";
    cout << " +--------------------------------------------------+\n";
    cout << "\e[0m"; 
    cout << " (Presiona ENTER para continuar)";
    cin.ignore();
    cin.get();
}

// --- GENERADOR DE PREMIOS (CRIPTOGRAFIA URL) ---
void generarPremio(int finalNum) {
    crearCarpetaPremios(); 
    string nombreArchivo = "premios/ARCHIVO_CLASIFICADO_" + to_string(finalNum) + ".txt";
    ofstream archivo(nombreArchivo);
    
    if (archivo.is_open()) {
        archivo << "=========================================\n";
        archivo << "  SISTEMA Q35T4 - FRAGMENTO " << finalNum << "\n";
        archivo << "=========================================\n\n";
        
        if (finalNum == 1) {
            archivo << ">> FRAGMENTO 1 RECUPERADO\n\n";
            archivo << "Para leer esto, mira el artefacto (QWERTY) que usas para comunicarte con la maquina:\n\n";
            archivo << "- El primer simbolo es el genesis de todos los numeros.\n";
            archivo << "- Baja a la fila central, busca la letra que le sigue a la 'F'.\n";
            archivo << "- Su hermana gemela justo a la derecha.\n";
            archivo << "- Sube a la derecha del todo y gritalo fuerte (Mayuscula).\n";
            archivo << "- Cae al extremo izquierdo de la fila central, en un susurro.\n";
            archivo << "- El numero que representa los pecados capitales.\n";
            archivo << "- En la fila central, acorralada entre la J y la L.\n";
            archivo << "- Sube, atrapada entre la Q y la E.\n";
            archivo << "- Termina en el vacio numerico absoluto.\n";
        } else if (finalNum == 2) {
            archivo << ">> FRAGMENTO 2 RECUPERADO\n\n";
            archivo << "Anota el 2do eslabon, cuidando que lo que se 'grita' es Grande y lo que se 'susurra' es pequeno:\n\n";
            archivo << "1. La letra de la paz, gritada.\n";
            archivo << "2. El simbolo quimico del Uranio.\n";
            archivo << "3. La incognita matematica por excelencia, gritada.\n";
            archivo << "4. La misma letra de la paz, pero humillada (susurrada).\n";
            archivo << "5. El inicio del alfabeto, en silencio.\n";
            archivo << "6. Los mares del mundo tienen este numero.\n";
            archivo << "7. La nota musical 'Re' en el sistema anglosajon, a todo pulmon.\n";
            archivo << "8. El numero romano mil.\n";
            archivo << "9. La incognita matematica de nuevo, pero disminuida.\n";
        } else if (finalNum == 3) {
            archivo << ">> FRAGMENTO 3 RECUPERADO\n\n";
            archivo << "[NOTA DEL SISTEMA Q35T4: Archivo corrupto. Intentando traducir de Hexadecimal a Estandar ASCII]\n\n";
            archivo << "BITACORA DE CAUM:\n";
            archivo << "Dia 67. El sector 46 ha caido bajo las raices.\n";
            archivo << "La temperatura del nucleo llego a 54 grados.\n";
            archivo << "La anomalia 76 se ha repetido.\n";
            archivo << "Nivel de contencion en 37.\n";
            archivo << "Repito, anomalia 76 inminente.\n";
            archivo << "El especimen 6B ha escapado del refugio.\n";
            archivo << "Las camaras 55 y 62 estan destruidas. Es el fin.\n";
        } else if (finalNum == 4) {
            archivo << ">> FRAGMENTO FINAL RECUPERADO\n\n";
            archivo << "Entre los escombros se encontro el cierre de la llave:\n\n";
            archivo << "- h (hotel, minuscula)\n";
            archivo << "- N (Noviembre, Mayuscula)\n";
            archivo << "- v (victor, minuscula)\n";
            archivo << "- P (Papa, Mayuscula)\n";
            archivo << "- 50 dividido en sus dos cifras separadas.\n\n";
            archivo << "--- EL MAPA DE LAS RUTAS ---\n";
            archivo << "Toma el camino de la gran 'G'. Conduce (Drive) por la red hacia sus carpetas (folders).\n";
            archivo << "Une los 4 fragmentos exactamente en el orden de los finales (1, 2, 3, 4).\n";
        } else if (finalNum == 5) {
            archivo << "=========================================\n";
            archivo << "  ANOMALIA CRITICA - ERROR DE USUARIO\n";
            archivo << "=========================================\n\n";
            archivo << "Registro de Q35T4:\n";
            archivo << "Alejate del teclado. No hay premios para el caos.\n";
            archivo << "Solo silencio.\n";
        }
        
        archivo.close();
        if(finalNum == 5) mostrarPopup("SISTEMA Q35T4", "Se ha generado un registro vacio.\nBusca la carpeta 'premios' en la ubicacion actual de este simulador.");
        else mostrarPopup("DESCARGA LISTA", "Archivo Clasificado_" + to_string(finalNum) + " guardado con exito.\nBusca la carpeta 'premios' en la ubicacion actual de este simulador.");
    }
}

static void clearConsole() {
    cout << "\033[H\033[J" << flush;
}

static void toLower(string& s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return tolower(c); });
}

void moveSequenceStr(RubikCube& cube, vector<string> ops) {
    for(string op : ops) {
        if (op == "r") cube.rotateSide(Position::right, false);
        else if (op == "-r") cube.rotateSide(Position::right, true);
        else if (op == "l") cube.rotateSide(Position::left, false);
        else if (op == "-l") cube.rotateSide(Position::left, true);
        else if (op == "u") cube.rotateSide(Position::up, false);
        else if (op == "-u") cube.rotateSide(Position::up, true);
        else if (op == "d") cube.rotateSide(Position::down, false);
        else if (op == "-d") cube.rotateSide(Position::down, true);
        else if (op == "f") cube.rotateSide(Position::front, false);
        else if (op == "-f") cube.rotateSide(Position::front, true);
        else if (op == "b") cube.rotateSide(Position::back, false);
        else if (op == "-b") cube.rotateSide(Position::back, true);
    }
}

int main() {
    srand(time(NULL)); 
    cargarProgreso(); // Carga el lore guardado de partidas anteriores
    
    RubikCube c;
    vector<string> historial;
    int spamInvalidos = 0; 
    
    vector<string> scramble = {"u", "r", "-f", "d", "l", "-b", "r", "-u"};
    moveSequenceStr(c, scramble);
    int movimientosIdeales = 8; 

    clearConsole();
    cout << "\e[1m--- SIMULADOR DE CUBO MUY NORMAL ---\e[0m\n\n";
    cout << "Bienvenido. Soy un cubo. Por favor, no me rompas.\n\n";
    
    string opt;
    bool jugando = true;

    while (jugando) {
        pp::printRubikCube(c);
        
        cout << "\n[ Contador de Movimientos: " << historial.size() << " ]\n";
        cout << "Que quieres hacer? (r, -r, u, -u, f, -f... / 'mezclar' / 'listado' / 'q' salir): ";
        
        cin >> opt;
        toLower(opt);
        clearConsole();

        // COMANDOS DE JUEGO Y HERRAMIENTAS
        if (opt == "mezclar") {
            c.reset();
            c.shuffle(); 
            historial.clear();
            movimientosIdeales = 50; 
            spamInvalidos = 0;
            mostrarPopup("SISTEMA", "El cubo ha sido revuelto caoticamente. Buena suerte.");
            continue;
        } else if (opt == "listado") {
            clearConsole();
            cout << "\e[38;5;226m=================================================\e[0m\n";
            cout << "\e[1m          ARCHIVO DE LORE DESBLOQUEADO\e[0m\n";
            cout << "\e[38;5;226m=================================================\e[0m\n\n";
            
            cout << "\e[1m[ DATOS CURIOSOS ]\e[0m (" << datosDesbloqueados.size() << "/" << datosCuriosos.size() << ")\n\n";
            int count = 1;
            for (int i : datosDesbloqueados) {
                cout << " " << count++ << ". " << datosCuriosos[i] << "\n\n";
            }
            if(datosDesbloqueados.empty()) cout << "  (Aun no has descubierto ningun dato curioso)\n\n";
            
            cout << "\e[1m[ MENSAJES RAROS ]\e[0m (" << rarosDesbloqueados.size() << "/" << mensajesRaros.size() << ")\n\n";
            count = 1;
            for (int i : rarosDesbloqueados) {
                cout << " " << count++ << ". \e[38;5;208m" << mensajesRaros[i] << "\e[0m\n\n";
            }
            if(rarosDesbloqueados.empty()) cout << "  (Aun no has descubierto ningun mensaje raro)\n\n";
            
            cout << "\e[38;5;246mPresiona ENTER para volver al simulador...\e[0m";
            cin.ignore();
            cin.get();
            clearConsole();
            continue;
        }

        // EASTER EGGS INOCENTES Y PISTAS
        if (opt == "hola") { mostrarPopup("CUBO DICE", "Hola. Sigo siendo un cubo. Saludos."); spamInvalidos = 0; continue; }
        else if (opt == "perro") { mostrarPopup("GUAU", "Acariciaste al cubo. El cubo mueve la cola."); spamInvalidos = 0; continue; }
        else if (opt == "pista" || opt == "hint") {
            mostrarPopup("SISTEMA Q35T4", "METODOS DE RESOLUCION REGISTRADOS:\n- Metodo Principiante (Capa por Capa)\n- Metodo CFOP (Fridrich)\n- Metodo Roux\n- Metodo ZZ\n\nNo se proporcionara mas informacion.");
            spamInvalidos = 0;
            continue;
        }

        bool isRotacion = false;
        bool isCamara = false;

        if (opt == "r") { c.rotateSide(Position::right, false); isRotacion = true; }
        else if (opt == "-r") { c.rotateSide(Position::right, true); isRotacion = true; }
        else if (opt == "l") { c.rotateSide(Position::left, false); isRotacion = true; }
        else if (opt == "-l") { c.rotateSide(Position::left, true); isRotacion = true; }
        else if (opt == "u") { c.rotateSide(Position::up, false); isRotacion = true; }
        else if (opt == "-u") { c.rotateSide(Position::up, true); isRotacion = true; }
        else if (opt == "d") { c.rotateSide(Position::down, false); isRotacion = true; }
        else if (opt == "-d") { c.rotateSide(Position::down, true); isRotacion = true; }
        else if (opt == "f") { c.rotateSide(Position::front, false); isRotacion = true; }
        else if (opt == "-f") { c.rotateSide(Position::front, true); isRotacion = true; }
        else if (opt == "b") { c.rotateSide(Position::back, false); isRotacion = true; }
        else if (opt == "-b") { c.rotateSide(Position::back, true); isRotacion = true; }
        // Movimientos de camara (No cuentan como rotaciones)
        else if (opt == "h") { c.turn(true, false); isCamara = true; }
        else if (opt == "-h") { c.turn(true, true); isCamara = true; }
        else if (opt == "v") { c.turn(false, false); isCamara = true; }
        else if (opt == "-v") { c.turn(false, true); isCamara = true; }
        else if (opt == "q") { jugando = false; continue; }
        else {
            // TROLLEO DE TECLADO ROTO:
            spamInvalidos++;
            if (spamInvalidos >= 5) {
                clearConsole();
                cout << "\e[38;5;196m"; 
                cout << "\n[ ERROR CRITICO DE SISTEMA ]\n";
                cout << "Se han detectado demasiadas entradas no validas.\n";
                cout << "Integridad del cubo: COMPROMETIDA.\n";
                cout << "Fragmentacion: 43 QUINTILLONES DE PIEZAS.\n\n";
                cout << "      /\\ /\\ /\\\n";
                cout << "     /  \\  /  \\\n";
                cout << "    /____\\/____\\\n";
                cout << "    \\    /\\    /\n";
                cout << "     \\  /  \\  /\n";
                cout << "      \\/ /\\ \\/\n\n";
                cout << "El simulador se cerrara permanentemente.\n";
                cout << "\e[0m"; 
                cout << "Presiona ENTER para aceptar tu destino...";
                cin.ignore();
                cin.get();
                
                mostrarPopup("Q35T4", "Jaja, es broma. \nPero en serio, deja de golpear el teclado.");
                spamInvalidos = 0;
            }
            continue; 
        }

        // LEY DE PROBABILIDAD DE LORE AL GIRAR
        if (isRotacion) {
            historial.push_back(opt);
            spamInvalidos = 0; 
            
            if (!c.isSolved()) {
                int chance = rand() % 100;
                bool intentoRaro = (chance < 5);  // 5% probabilidad
                bool intentoNormal = (!intentoRaro && chance < 20); // 15% probabilidad

                if (intentoRaro) {
                    vector<int> disponibles;
                    for (int i = 0; i < mensajesRaros.size(); i++) {
                        if (rarosDesbloqueados.find(i) == rarosDesbloqueados.end()) disponibles.push_back(i);
                    }
                    if (!disponibles.empty()) {
                        int elegido = disponibles[rand() % disponibles.size()];
                        rarosDesbloqueados.insert(elegido);
                        guardarProgreso();
                        mostrarPopup("MENSAJE RARO ENCONTRADO", mensajesRaros[elegido]);
                    } else {
                        intentoNormal = true; // Si ya se tienen todos los raros, intenta dar uno normal
                    }
                }

                if (intentoNormal) {
                    vector<int> disponibles;
                    for (int i = 0; i < datosCuriosos.size(); i++) {
                        if (datosDesbloqueados.find(i) == datosDesbloqueados.end()) disponibles.push_back(i);
                    }
                    if (!disponibles.empty()) {
                        int elegido = disponibles[rand() % disponibles.size()];
                        datosDesbloqueados.insert(elegido);
                        guardarProgreso();
                        mostrarPopup("DATO CURIOSO", datosCuriosos[elegido]);
                    } else if (rarosDesbloqueados.size() == mensajesRaros.size() && !mensajeFinalMostrado) {
                        // Si ya tiene el 100% de todo, muestra el mensaje de burla solo una vez
                        mostrarPopup("SISTEMA", "FELICIDADES PERDISTE EL TIEMPO ya no hay mas datos curiosos, disfruta el cubo.");
                        mensajeFinalMostrado = true;
                        guardarProgreso();
                    }
                }
            }
        }

        if (c.isSolved() && jugando) {
            pp::printRubikCube(c);
            
            int movJugador = historial.size();
            float precision = 0.0;
            if (movJugador > 0) {
                precision = ((float)movimientosIdeales / (float)movJugador) * 100.0;
                if (precision > 100.0) precision = 100.0; 
            }

            int finalNum = 1;
            int countFB = 0;
            int countD = 0;

            for (string m : historial) {
                if (m == "f" || m == "-f" || m == "b" || m == "-b") countFB++;
                if (m == "d" || m == "-d") countD++;
            }

            if (movJugador > 130) finalNum = 5; 
            else if (countFB <= 4 && movJugador < 100) finalNum = 4; 
            else if (countD <= 4 && movJugador < 100) finalNum = 3; 
            else if (movJugador <= 65) finalNum = 2; 
            else finalNum = 1; 

            cout << "\n";

            if (finalNum == 5) {
                mostrarPopup("SISTEMA Q35T4", "Felicidades? eh ciertamente lo resolviste pero... no se como esto es incomodo.....\n METODO DETECTADO: Fuerza Bruta / Locura.");
            } else if (finalNum == 4) {
                mostrarPopup("SISTEMA Q35T4", "FELICIDADES POR COMPLETAR DE ESTA FORMA.\n METODO DETECTADO: Algoritmo ZZ. Excelente orientacion de aristas.");
            } else if (finalNum == 3) {
                mostrarPopup("SISTEMA Q35T4", "FELICIDADES POR COMPLETAR DE ESTA FORMA.\n METODO DETECTADO: Algoritmo Roux. Construccion de bloques optima.");
            } else if (finalNum == 2) {
                mostrarPopup("SISTEMA Q35T4", "FELICIDADES POR COMPLETAR DE ESTA FORMA.\n METODO DETECTADO: Algoritmo CFOP (Fridrich). Velocidad de Speedcuber.");
            } else if (finalNum == 1) {
                mostrarPopup("SISTEMA Q35T4", "FELICIDADES POR COMPLETAR DE ESTA FORMA.\n METODO DETECTADO: Principiante (Capa por Capa). Lento pero seguro.");
            }

            if (movJugador <= (movimientosIdeales + 20)) {
                int loreIndex = rand() % mensajesEspeciales.size();
                mostrarPopup("SISTEMA Q35T4: MEMORIA DESBLOQUEADA POR ALTA EFICIENCIA", mensajesEspeciales[loreIndex]);
            }

            cout << "\n[1] Recibir Archivo del Final\n[2] Seguir jugando\nElige un numero: ";
            string eleccion;
            cin >> eleccion;

            if (eleccion == "1") {
                generarPremio(finalNum);
                jugando = false; 
            } else {
                historial.clear();
                c.reset();
                c.shuffle();
                movimientosIdeales = 50;
                spamInvalidos = 0;
                clearConsole();
            }
        }
    }

    return 0;
}