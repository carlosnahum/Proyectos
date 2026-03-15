// JuegoBasicoPOO.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

class Personaje { //representa a cualquier personaje del juego, ya sea el jugador o el monstruo. Esta será la clase base de la que heredarán tanto el jugador como el monstruo.

protected: //Contiene los atributos comunes a ambos personajes, como el nombre, la vida, el ataque y la defensa.
    string nombre;
    int vida;
    int ataque;
    int defensa;

public:

	Personaje(string n, int v, int a, int d) {// Se define un constructor que inicializa estos atributos.
        nombre = n;
        vida = v;
        ataque = a;
        defensa = d;
    }
    //se definen métodos para atacar, recibir daño, verificar si el personaje está vivo y mostrar su estado actual.
    int atacar() {
        return rand() % ataque + 1;
    }

    void recibirDanio(int danio) {

        int danoReal = danio - defensa;

        if (danoReal < 0)
            danoReal = 0;

        vida -= danoReal;

        if (vida < 0)
            vida = 0;
    }

    bool estaVivo() {
        return vida > 0;
    }

    void mostrarEstado() {
        cout << nombre << " - Vida: " << vida << endl;
    }
    void mostrarDef() {
        cout << "Defensa " << defensa << endl;
    }

    string getNombre() {
        return nombre;
    }
};

class Jugador : public Personaje { //representa al jugador controlado por el usuario. Hereda de la clase Personaje y agrega un atributo específico para el jugador, que es la cantidad de pociones que tiene disponibles para curarse durante el combate.

private:
    int pociones;

public:

    Jugador(string n) : Personaje(n, 100, 20, 5) {// El constructor del jugador inicializa los atributos heredados de la clase Personaje con valores específicos para el jugador.
        pociones = 3;
    }

    void usarPocion() {// El atributo vida es usado desde la clase base Personaje

        if (pociones > 0) {
            vida += 20;
            pociones--;

            cout << "Usaste una pocion. Vida +20\n";
            cout << "Te quedan: " << pociones << " pociones\n";
        }
        else {
            cout << "No tienes pociones\n";
        }
    }

    int getPociones() {
        return pociones;
    }
};

class Monstruo : public Personaje { //representa al enemigo que el jugador debe enfrentar. Hereda de la clase Personaje y agrega un atributo específico para el monstruo, que es su tipo (por ejemplo, "Dragón", "Troll", etc.).

private:
    string tipo;

public:

    Monstruo(string t) : Personaje(t, 80, 18, 3) {// El constructor del monstruo inicializa los atributos heredados de la clase Personaje con valores específicos para el monstruo.
        tipo = t;
    }

    int ataqueEspecial() {
        return rand() % 25 + 5;
    }
};

class Juego {// representa la lógica del juego en sí. Contiene instancias de la clase Jugador y Monstruo.

private:
    Jugador jugador;
    Monstruo monstruo;//Se define a jugador y monstruo como atributos de Juego. A esto se le llama composición, ya que el juego "compone" a ambos personajes dentro de su estructura.
public:

    Juego(string nombreJugador, string tipoMonstruo)
        : jugador(nombreJugador), monstruo(tipoMonstruo) {// El constructor del juego inicializa las instancias de Jugador y Monstruo utilizando los nombres proporcionados como argumentos.
    }

    void turnoJugador() {

        int opcion;
        //Al seleccionar las distintas opciones realiza los metodos declarados en la clase Personaje y sus respectivas clases derivadas.
        cout << "\nTu turno\n";
        cout << "1. Atacar\n";
        cout << "2. Defender\n";
        cout << "3. Usar pocion\n";

        cin >> opcion;

        if (opcion == 1) {

            int dano = jugador.atacar();
            monstruo.recibirDanio(dano);

            cout << "Atacaste e hiciste "
                << dano << " de dano\n";
            cout << "Pero el monstruo se defiende \n";
            monstruo.mostrarDef();
        }

        else if (opcion == 2) {

            cout << "Te preparas para defender\n";
            jugador.mostrarDef();
        }

        else if (opcion == 3) {

            jugador.usarPocion();
        }
    }

    void turnoMonstruo() {// El turno del monstruo es automático, elige atacar o usar su ataque especial de forma aleatoria.

        if (!monstruo.estaVivo())
            return;

        cout << "\nTurno del monstruo\n";

        int dano = monstruo.atacar();

        jugador.recibirDanio(dano);

        cout << "El monstruo ataca y hace " << dano << " de dano\n";
        cout << "Pero "<< jugador.getNombre() <<" se defiende\n";
        jugador.mostrarDef();
    }

    void mostrarEstado() {// Muestra el estado actual del jugador y el monstruo, incluyendo su vida y otros atributos relevantes.

        cout << "\nEstado actual\n";

        jugador.mostrarEstado();
        monstruo.mostrarEstado();
    }

    void iniciar() {// El método iniciar() es el punto de entrada para comenzar el juego. Contiene un bucle que continúa hasta que el jugador o el monstruo mueren, alternando los turnos entre ambos personajes.

        while (jugador.estaVivo() && monstruo.estaVivo()) {

            mostrarEstado();

            turnoJugador();

            turnoMonstruo();
        }

        cout << "\nResultado del combate\n";

        if (jugador.estaVivo())
            cout << "Ganaste la batalla\n";
        else
            cout << "El monstruo te derroto\n";
    }
};

int main() {

    srand(time(0));// Se utiliza srand(time(0)) para inicializar la semilla del generador de números aleatorios con el tiempo actual.

    string nombre;

    cout << "Nombre del jugador: ";
    cin >> nombre;

    Juego juego(nombre, "Dragon");

    juego.iniciar();

    return 0;
}
// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
