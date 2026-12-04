// ============================================================
// Combinations (LeetCode 77) - enfoque del for
//
// Tiempo:  O(k * C(n, k))  -> hay C(n, k) combinaciones y copiar cada
//          una cuesta k.
// Espacio: O(k) de pila de recursión (sin contar la salida).
// ============================================================
//
// IDEA
// Cada llamada responde: "¿cuál es el SIGUIENTE número de la combinación?"
// y prueba todos los candidatos posibles con un for.
//
// QUÉ ES i
// El inicio del pool de candidatos. En esta llamada puedo elegir cualquier
// número del rango [i, n].
//   - i NO es la longitud de curr (eso es curr.size()).
//   - i = (último número elegido) + 1. Con curr vacío es 1 (se cuenta
//     desde 0, por eso la raíz arranca en 1).
//   - Los números menores que i ya no están disponibles: o ya los elegí,
//     o el for de un ancestro los saltó (y las combinaciones que los
//     usaban ya salieron en ramas anteriores).
//
// ÁRBOL con n = 5, k = 2
//   La raíz tiene 5 hijos ([1] a [5]). [1] tiene 4 hijos, [2] tiene 3,
//   [3] tiene 2, [4] tiene 1 y [5] ninguno (entra con i = 6 > n).
//   16 llamadas = 1 raíz + 5 + 10 hojas, y 10 hojas = C(5, 2).
//   Con k = 3 el árbol baja un nivel: 26 llamadas y 10 hojas = C(5, 3).
//
// EJEMPLO DEL VAIVÉN en el nodo [1] (i = 2)
//   j = 2: push_back(2) -> [1,2]; helper(3) guarda [1,2] y regresa;
//          pop_back() -> [1]
//   j = 3: push_back(3) -> [1,3]; helper(4) guarda [1,3] y regresa;
//          pop_back() -> [1]
//   curr vuelve a ser igual que cuando entré al for, por eso el siguiente
//   j da [1,3] y no [1,2,3].
// ============================================================
class Solution {
   public:
    // curr se pasa por referencia: es UNA sola lista compartida por todas
    // las llamadas. Por eso hay que deshacer (pop_back) lo que se agregó.
    void helper(int i, vector<vector<int>>& combinations, vector<int>& curr, int n, int k) {
        // Caso base 1: combinación completa.
        // push_back(curr) en C++ COPIA el vector. (En Python haría falta
        // curr.copy(), si no combinations queda con referencias a la
        // misma lista, que al final queda vacía.)
        if ((int)curr.size() == k) {
            combinations.push_back(curr);
            return;
        }

        // Caso base 2: el pool está vacío (i = n + 1), no queda nada por
        // elegir y todavía no llego a k. Ejemplo: n = 5, k = 2, nodo [5]
        // entra con i = 6. Es una rama sin salida.
        if (i > n) return;

        // Recorre todos los candidatos j del pool [i, n].
        for (int j = i; j <= n; j++) {
            // 1) ELEGIR j (baja una arista del árbol).
            curr.push_back(j);

            // 2) EXPLORAR: el hijo solo ve lo que queda DESPUÉS de j.
            //    Es j + 1 y no i + 1: con i + 1 el hijo de j = 3 podría
            //    elegir el 2 y saldría [3,2], repetido de [2,3].
            helper(j + 1, combinations, curr, n, k);

            // 3) DESHACER (backtrack): quita j y sube una arista. Después el
            //    for pasa al siguiente candidato.
            curr.pop_back();
        }

        // Optimización opcional: no entrar a nodos que ya no pueden llegar
        // a k elementos (evita ramas como [5] con k = 2). Cambia la
        // condición del for por:
        //   for (int j = i; j <= n - (k - (int)curr.size()) + 1; j++)
    }

    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> combinations;
        vector<int> curr;

        helper(1, combinations, curr, n, k);

        return combinations;
    }
};

// ============================================================
// PENDIENTE: el otro enfoque (tomar o saltar)
//
// Cada llamada decide si incluye el número i:
//     curr.push_back(i);  helper(i + 1, ...);   // tomo i
//     curr.pop_back();    helper(i + 1, ...);   // salto i
// Las dos ramas llaman con i + 1. Aquí i es "el número que estoy
// decidiendo ahora", no el inicio del pool.
//
// Relación con este código: el for es la cadena de "saltar" de ese
// árbol, desenrollada (cada iteración j = "salté i..j-1 y tomé j").
// Por eso tomar o saltar hace más llamadas: con n = 3, k = 2 son 13
// contra 7 del for. Sirve para problemas de "incluir o no" (Subsets).
// TODO: escribir esa versión yo mismo y practicar de nuevo ambas.
//
// PLANTILLA para cualquier problema de backtracking (responder antes
// de escribir código):
//   1) ¿Qué elijo en cada nivel?    -> candidatos del for
//   2) ¿Qué le paso al hijo?        -> aquí j + 1
//   3) ¿Cuándo paro y qué guardo?   -> aquí curr.size() == k
// ============================================================