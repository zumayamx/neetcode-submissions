class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // Lista de adyacencia dirigida: adj[u] guarda pares (peso, v) de las aristas u -> v.
        // Los nodos van de 1 a n, así que el índice 0 no se usa.
        vector<vector<pair<int, int>>> adj(n + 1);
        for (auto& t : times) {
            adj[t[0]].push_back({t[2], t[1]});
        }

        // Min-heap de (tiempo en que la señal podría llegar al nodo, nodo).
        // Puede haber varias entradas para el mismo nodo con tiempos distintos;
        // la primera que sale es la mejor, porque salen en orden creciente de tiempo.
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, k});  // la señal sale de k en el tiempo 0

        vector<bool> done(n + 1, false);  // done[u] = ya se conoce el tiempo definitivo de u
        int count = 0;                    // cuántos nodos ya recibieron la señal
        int lastArrival = 0;              // tiempo de llegada del último nodo confirmado

        // count < n: faltan nodos por confirmar.
        // !pq.empty(): todavía hay candidatos. Si el heap se vacía antes de confirmar
        // todos, los nodos restantes no son alcanzables desde k.
        while (count < n && !pq.empty()) {
            auto [time, u] = pq.top();
            pq.pop();

            // Entrada vieja: u ya fue confirmado con un tiempo menor o igual.
            // Como los tiempos salen en orden creciente, esta entrada no puede mejorar nada.
            if (done[u]) continue;

            // Primera vez que sale u: time es el tiempo mínimo en que la señal llega a u.
            done[u] = true;
            count++;

            // Como los tiempos confirmados crecen, el último es el mayor hasta ahora.
            // Al final, lastArrival es el tiempo en que llega la señal al último nodo.
            lastArrival = time;

            // Relajar aristas: si la señal llega a u en 'time', por la arista u -> v llega a v en time + w.
            // Esa es la suma a lo largo de un camino desde k hasta v. Nunca sumamos tiempos de nodos distintos.
            for (auto [w, v] : adj[u]) {
                if (!done[v]) pq.push({time + w, v});
            }
        }

        // Si confirmamos todos los nodos, la respuesta es el máximo de sus tiempos (el último confirmado).
        // Si no, al menos un nodo nunca recibió la señal.
        return count == n ? lastArrival : -1;
    }
};