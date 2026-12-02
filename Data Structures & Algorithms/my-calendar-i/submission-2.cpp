// =====================================================================
// MY CALENDAR I — SEGMENT TREE DINÁMICO (approach "Hard", para practicar)
// =====================================================================
//
// IDEA GENERAL
// ------------
// Cada hora t es un "bloque" [t, t+1). Un evento [start, end) ocupa las
// horas start, start+1, ..., end-1. Para reservar hay que responder:
//   1) ¿Hay ALGUNA hora ya ocupada en [start, end-1]?   → query()
//   2) Si no, marcar todas esas horas como ocupadas.    → update()
//
// Cada nodo del árbol cubre un rango [l, r]. La raíz cubre TODAS las horas
// posibles y cada hijo cubre la mitad del rango de su padre.
//
// ¿POR QUÉ DINÁMICO? El rango es de 0 a 10^9. Un árbol completo tendría
// miles de millones de nodos. Pero con a lo mucho 1000 llamadas a book,
// casi todo el árbol nunca se visita. Así que los hijos se crean SOLO
// cuando una reserva los necesita. Un hijo en nullptr significa
// "nadie ha reservado nada en ese rango" = LIBRE.
//
// LAS 3 RELACIONES ENTRE NODO Y CONSULTA (plantilla de todo segment tree)
// ----------------------------------------------------------------------
//   # = horas de la consulta [qL, qR]     = = rango del nodo [l, r]
//
//   No se cruzan:      r < qL || l > qR       →  valor neutro
//       = = . . . .        . . . . = =
//       . . . # # .        . # # . . .
//
//   Nodo dentro:       qL <= l && r <= qR     →  usar el valor del nodo
//       . # # # # .
//       . . = = . .
//
//   Cruce parcial:     ninguna de las dos     →  bajar a los hijos
//       . . # # # .
//       = = = = . .
//
// Complejidad: O(log 10^9) ≈ 30 niveles por llamada → O(log C) por book.
// =====================================================================

struct Node {
    int l, r;           // Rango de horas que cubre este nodo: [l, r] (cerrado).
                        // Es redundante (se podría calcular al bajar), pero
                        // guardarlo hace mucho más claro el código.

    bool any = false;   // ¿Hay ALGO reservado en alguna parte de [l, r]?
                        // Sirve cuando una consulta cubre este nodo COMPLETO:
                        // la respuesta es directamente `any`, sin bajar.

    bool full = false;  // ¿TODO [l, r] está reservado?
                        // Sirve para marcar un rango entero de un solo golpe
                        // SIN crear hijos. Como las horas solo pasan de libre
                        // a ocupado (nunca al revés), full = true es definitivo.
                        // OJO: los hijos de un nodo full pueden no existir
                        // (nullptr), por eso query() debe revisar full antes
                        // de bajar; si no, encontraría nullptr y diría "libre".

    Node* left = nullptr;   // Hijo que cubre [l, mid].
    Node* right = nullptr;  // Hijo que cubre [mid + 1, r].
                            // nullptr = esa mitad nunca se tocó = libre.

    Node(int l, int r) : l(l), r(r) {};
};

class MyCalendar {
    Node* root;

   private:
    // -----------------------------------------------------------------
    // update: marca TODAS las horas de [qL, qR] como reservadas.
    // - qL, qR NUNCA cambian durante la recursión (es la reserva).
    // - node->l, node->r SÍ cambian: es el pedazo que cubre el nodo actual.
    // - NO revisa choques: book() ya lo hizo con query() antes.
    // - Precondición: el rango del nodo se cruza con [qL, qR]
    //   (por eso no hace falta el caso "no se cruzan" aquí: lo evitamos
    //   revisando mid antes de bajar a cada hijo).
    // -----------------------------------------------------------------
    void update(Node* node, int qL, int qR) {
        // CASO 1: el nodo está COMPLETAMENTE dentro de la reserva.
        //   qL <= l  → la reserva empieza en o antes del borde izquierdo
        //              (ninguna hora del nodo se asoma por la izquierda)
        //   r <= qR  → la reserva termina en o después del borde derecho
        //              (ninguna hora del nodo se asoma por la derecha)
        //   Ejemplo: reserva [2,4], nodo [2,3]
        //       0 1 2 3 4 5
        //       . . # # # .
        //       . . = = . .   → todos los = tienen # arriba → completo
        // Marcamos full y NO bajamos: este nodo representa todas esas horas.
        if (qL <= node->l && node->r <= qR) {
            node->full = true;
            node->any = true;
            return;
        }

        // CASO 2: la reserva cubre solo UNA PARTE del nodo.
        // No podemos poner full (hay horas del nodo que siguen libres),
        // así que partimos el rango en [l, mid] y [mid+1, r] y bajamos
        // SOLO a las mitades que la reserva toca.
        // (l + (r - l) / 2 es igual a (l + r) / 2 pero sin riesgo de overflow.)
        int mid = node->l + (node->r - node->l) / 2;

        // ¿La reserva toca la mitad IZQUIERDA [l, mid]?
        // Como ya sabemos que la reserva toca este nodo, basta ver dónde
        // EMPIEZA: si empieza en mid o antes, hay al menos un # a la izquierda.
        //   Ejemplo: reserva [2,4], nodo [0,3], mid = 1
        //       0 1 | 2 3
        //       . . | # # #   → qL=2 > mid=1 → nada a la izquierda → no se crea [0,1]
        if (qL <= mid) {
            // Crear el hijo solo cuando hace falta, ya con su rango.
            if (!node->left) {
                node->left = new Node(node->l, mid);
            }
            update(node->left, qL, qR);
        }

        // ¿La reserva toca la mitad DERECHA [mid+1, r]?
        // Basta ver dónde TERMINA: si termina después de mid, cruza la división.
        //   Ejemplo: reserva [2,4], nodo [4,5], mid = 4
        //       4 | 5
        //       # | .   → qR=4 no es > mid=4 → no cruza → no se crea [5,5]
        if (qR > mid) {
            if (!node->right) {
                node->right = new Node(mid + 1, node->r);
            }
            update(node->right, qL, qR);
        }

        // Si llegamos aquí, la reserva tocaba este nodo y algún hijo acaba
        // de marcar algo → seguro hay algo reservado debajo. No hace falta
        // combinar a los hijos: basta con any = true.
        // (full se queda en false: aunque los dos hijos estuvieran llenos,
        // no afecta la correctitud porque los hijos sí lo saben.)
        node->any = true;
    }

    // -----------------------------------------------------------------
    // query: ¿hay ALGUNA hora ya reservada en [qL, qR]?
    // NUNCA crea nodos. Por eso no usa mid: llama a los dos hijos y deja
    // que cada uno se filtre solo con los casos 0 y 1.
    // El orden de los casos importa.
    // -----------------------------------------------------------------
    bool query(Node* node, int qL, int qR) {
        // CASO 0: el hijo nunca se creó → ninguna reserva tocó este rango
        // → libre. Va PRIMERO porque si es nullptr no podemos leer node->l/r.
        if (!node) return false;

        // CASO 1: NO se cruzan. Pasa porque llamamos a AMBOS hijos sin
        // revisar mid, así que uno puede quedar totalmente fuera de la
        // consulta (no solo hojas: cualquier nodo).
        //   node->r < qL → el nodo está completamente a la IZQUIERDA
        //   node->l > qR → el nodo está completamente a la DERECHA
        //   Ejemplo: consulta [5,6], nodo [0,3]
        //       0 1 2 3 4 5 6
        //       = = = = . . .
        //       . . . . . # #   → 3 < 5 → no se cruzan → false
        //   (No importa que el nodo tenga cosas reservadas: están en horas
        //    que no estamos preguntando.)
        if (node->r < qL || node->l > qR) return false;

        // CASO 2: el nodo está LLENO y (por el caso 1) sí se cruza con la
        // consulta → alguna hora compartida está ocupada → choque.
        // Funciona aunque el cruce sea PARCIAL.
        // Va ANTES de bajar porque un nodo full puede no tener hijos:
        //   Ejemplo: reservado [2,3] como un solo nodo full; consulta [3,3].
        //   La hora 3 no tiene nodo propio (nullptr). Sin este caso,
        //   bajaríamos, veríamos nullptr y diríamos "libre" por error.
        if (node->full) return true;

        // CASO 3: el nodo está COMPLETAMENTE dentro de la consulta
        // (misma condición que el caso 1 de update).
        // Todo su rango es parte de lo que preguntamos → la respuesta es
        // exactamente su `any`. Evita bajar por todo el subárbol.
        //   Ejemplo: consulta [0,7], nodo raíz [0,7] → regresa any directo.
        if (qL <= node->l && node->r <= qR) return node->any;

        // CASO 4: cruce PARCIAL y el nodo no está lleno.
        // Su `any` no sirve: lo reservado podría estar en la parte que NO
        // preguntamos. Preguntamos a los dos hijos y combinamos con OR.
        // (El || deja de evaluar en cuanto la izquierda da true.)
        return query(node->left, qL, qR) || query(node->right, qL, qR);
    }

   public:
    // La raíz cubre todas las horas posibles. ¿Por qué 1e9 - 1?
    // end puede valer hasta 10^9 y la última hora que se marca es end - 1.
    // Al inicio solo existe la raíz: sin hijos, nada reservado.
    MyCalendar() { root = new Node(0, 1e9 - 1); }

    bool book(int startTime, int endTime) {
        // Convertir el intervalo semiabierto [start, end) a cerrado
        // [start, end - 1], porque los nodos usan rangos cerrados [l, r].
        // Ejemplo: book(10, 20) ocupa las horas 10..19; la hora 20 queda
        // libre, por eso book(20, 30) después sí se puede.
        int qL = startTime;
        int qR = endTime - 1;

        // Primero PREGUNTAR, después MARCAR. Si hay choque, no se toca el
        // árbol (el enunciado pide no agregar el evento). Si marcáramos
        // primero, siempre chocaríamos con nuestra propia reserva.
        if (query(root, qL, qR)) return false;

        update(root, qL, qR);
        return true;
    }
};

/**
 * Your MyCalendar object will be instantiated and called as such:
 * MyCalendar* obj = new MyCalendar();
 * bool param_1 = obj->book(startTime,endTime);
 */