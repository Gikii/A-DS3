// Graphs.cpp : Ten plik zawiera funkcję „main”. W nim rozpoczyna się i kończy wykonywanie programu.
//

#include <iostream>

using namespace std;


class List {
private:
    int* array;
    int size;
public:
    List(int m) :array(new int[m+1]), size(0) {};

    int getSize() {
        return size;
    }

    void put(int vertex) {
        array[size++] = vertex;
    }

    bool isEmpty() const {
        return size == 0;
    }

    void pop() {
        if (isEmpty()) {
            std::cout << "Lista pusta\n";
        }
        else {
            for (int i = 1; i < size; ++i) {
                array[i - 1] = array[i];
            }
            size--;
        }
    }

    int getNeighbour(int number) {
        return array[number-1];
    }

    ~List() {
        delete[] array;
    }
};

struct VertexinArr {
    int value;
    int index;
};

struct Queue {
    int start, end;
    int* queue;

    Queue(int max) {
        start = 0;
        end = 0;
        queue = new int[max];
    }

    void put(int vertex) {
        queue[end++] = vertex;
    }

    int getVertex() {
        int vertex = queue[start];
        return vertex;
    }
    void pop() {
        start++;
    }

    bool isEmpty() {
        if (start == end) {
            return true;
        }
        else return false;
    }

    int getSize() {
        int size = end - start;
        return size;
    }

    ~Queue() {
        delete[] queue;
    }
};

void merge(VertexinArr vertexinArr[], int left, int mid, int right) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;


    VertexinArr* leftArr = new VertexinArr[leftSize];
    VertexinArr* rightArr = new VertexinArr[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftArr[i] = vertexinArr[left + i];
    }

    for (int i = 0; i < rightSize; i++) {
        rightArr[i] = vertexinArr[mid + 1 + i];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < leftSize && j < rightSize) {
        if (leftArr[i].value >= rightArr[j].value) {
            vertexinArr[k] = leftArr[i];
            i++;
        }
        else {
            vertexinArr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    while (i < leftSize) {
        vertexinArr[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < rightSize) {
        vertexinArr[k] = rightArr[j];
        j++;
        k++;
    }



    delete[] leftArr;
    delete[] rightArr;

}

void mergeSort(VertexinArr vertexinArr[], int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSort(vertexinArr, left, mid);
    mergeSort(vertexinArr, mid + 1, right);

    merge(vertexinArr, left, mid, right);
}

void heapify(int* array, int numbers, int i) {
    int largest = i;
    int left = i * 2 + 1;
    int right = i * 2 + 2;


    if (left<numbers && array[left] > array[largest]) {
        largest = left;
    }

    if (right<numbers && array[right] > array[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(array[i], array[largest]);
        heapify(array, numbers, largest);

    }
}

void heapSort(int* array, int numbers) {
    for (int i = numbers / 2 - 1; i >= 0; i--) {
        heapify(array, numbers, i);
    }

    for (int i = numbers - 1; i > 0; i--) {
        swap(array[0], array[i]);
        heapify(array, i, 0);
    }


}

void dfs(List** graph, int vertex, int* visited) {
    if (visited[vertex]) {
        return;
    }
    visited[vertex] = 1;

    for (int i = 1; i <= graph[vertex]->getSize(); i++) {
        dfs(graph, graph[vertex]->getNeighbour(i), visited);
    }

}


void degreeSequence(List** graph, int n) {
    int* array = new int[n];

    for (int i = 0; i < n; i++) {
        array[i] = graph[i + 1]->getSize();
    }

    heapSort(array, n);
    for (int i = n - 1; i >= 0; i--) {
        printf("%d ", array[i]);
    }
    printf("\n");
    delete[] array;
}


void numberOfComponents(List** graph, int n) {
    int* visited = new int[n + 1];
    for (int i = 1; i <= n; i++) {
        visited[i] = 0;
    }

    int numberofcomponents = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            numberofcomponents++;
            dfs(graph, i, visited);
        }
    }
    printf("%d\n", numberofcomponents);
    delete[] visited;
}

void numberOfCompleteEdges(List** graph, long long n) {
    long long edges = 0;
    for (int i = 1; i <= n; i++) {
        edges += (long long)graph[i]->getSize();
    }
    edges /= 2;
    long long edgesOffullGraph = n * (n - 1) / 2;
    long long numberOfCompleteEdges = edgesOffullGraph - edges;
    printf("%lld\n", numberOfCompleteEdges);
}

bool dfsSetSide(List** graph, int vertex, int* side, int color) {
    if (graph[vertex]->getSize() == 0) {
        return true;
    }

    if (side[vertex] != 0) {
        return side[vertex] == color;
    }
    side[vertex] = color;

    for (int i = 1; i <= graph[vertex]->getSize(); i++) {
        if (!dfsSetSide(graph, graph[vertex]->getNeighbour(i), side, -color)) {
            return false;
        }
    }
    return true;
}

void bipartiteness(List** graph, int n) {
    int* side = new int[n + 1];
    for (int i = 1; i <= n; i++) {
        side[i] = 0;
    }

    int result = 1;

    for (int i = 1; i <= n; i++) {
        if (side[i] == 0 && !dfsSetSide(graph, i, side, 1)) {
            result = 0;
            break;
        }
    }

    if (result) {
        printf("T\n");
    }
    else printf("F\n");

    delete[] side;

}

int findLowestColor(int* neighboursColor, int neighboursSize) {
    heapSort(neighboursColor, neighboursSize);

    int smallestColor = 1;
    for (int i = 0; i < neighboursSize; i++) {
        if (neighboursColor[i] == smallestColor) {
            smallestColor++;
        }
    }
    return smallestColor;
}

void greedy(List** graph, int n) {
    int* colors = new int[n + 1];
    for (int i = 1; i <= n; i++) {
        colors[i] = 0;
    }


    for (int i = 1; i <= n; i++) {
        int neighboursSize = graph[i]->getSize();
        int* neighboursColor = new int[neighboursSize];
        for (int j = 0; j < neighboursSize; j++) {
            neighboursColor[j] = colors[graph[i]->getNeighbour(j + 1)];
        }

        int lowestColor = findLowestColor(neighboursColor, neighboursSize);
        if (colors[i] == 0) {
            colors[i] = lowestColor;
        }
        delete[] neighboursColor;
    }

    for (int i = 1; i <= n; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");
    delete[] colors;
}

void LF(List** graph, int n) {
    int* colors = new int[n + 1];
    for (int i = 1; i <= n; i++) {
        colors[i] = 0;
    }

    VertexinArr* vertexinArr = new VertexinArr[n];
    for (int i = 0; i < n; i++) {
        vertexinArr[i].index = i + 1;
        vertexinArr[i].value = graph[i + 1]->getSize();
    }

    mergeSort(vertexinArr, 0, n - 1);

    for (int i = 0; i < n; i++) {
        int currentGraph = vertexinArr[i].index;
        int neighboursSize = vertexinArr[i].value;
        int* neighboursColor = new int[neighboursSize];
        for (int j = 0; j < neighboursSize; j++) {
            neighboursColor[j] = colors[graph[currentGraph]->getNeighbour(j + 1)];
        }

        int lowestColor = findLowestColor(neighboursColor, neighboursSize);
        if (colors[currentGraph] == 0) {
            colors[currentGraph] = lowestColor;
        }

        delete[] neighboursColor;
    }


    for (int i = 1; i <= n; i++) {
        printf("%d ", colors[i]);
    }
    printf("\n");

    delete[] vertexinArr;
    delete[] colors;
}




  

void eccentricity(List** graph, int n) {
    int* visited = new int[n + 1];
    for (int i = 1; i <= n; i++) {
        visited[i] = 0;
    }
    

    for (int vertex = 1; vertex <= n; vertex++) {
        if (graph[vertex]->getSize()==0) {
            printf("0 ");
            continue;
        }        
        Queue queue(n);

        queue.put(vertex);
        int counter = 0;

        visited[vertex] = vertex;
        int distance = -1;

        counter++;

        while (!queue.isEmpty()) {
            int size = queue.getSize();
            for (int i = 0; i < size; i++) {
                int firstVertex = queue.getVertex();
                queue.pop();
                for (int j = 1; j <= graph[firstVertex]->getSize(); j++) {
                    int neighbour = graph[firstVertex]->getNeighbour(j);
                    if (visited[neighbour] != vertex) {
                        counter++;
                        if (counter == n) {
                            distance++;
                            while (!queue.isEmpty()) {
                                queue.pop();
                            }
                            break;
                        }
                        queue.put(neighbour);
                        visited[neighbour] = vertex;
                    }
                }
                if (counter == n) {
                    break;
                }
            }
            distance++;
        }
        printf("%d ", distance);

    }


    printf("\n");
    delete[] visited;
}
int readNumber() {
    int number = 0;
    char ch = getchar();
    while (ch < '0' || ch>'9') {
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        number = number * 10 + (ch - '0');
        ch = getchar();
    }
    return number;
}

int main() {

    
    int k = readNumber();
    for (int m = 0; m < k; m++) {
        long long n = readNumber();
        List** graph = new List * [n + 1]; 

        for (int i = 1; i <= n; i++) {
            int numbersofNeighbours = readNumber();
            graph[i] = new List(numbersofNeighbours); 

            for (int j = 1; j <= numbersofNeighbours; j++) {
                int vertex = readNumber();
                graph[i]->put(vertex);
            }
        }

        degreeSequence(graph, n);			//1
        numberOfComponents(graph, n);		//2
        bipartiteness(graph, n);			//3
        eccentricity(graph, n);				//4
        printf("?\n");						//5
        greedy(graph, n);					//6a
        LF(graph, n);						//6b
        printf("?\n");						//6c
        printf("?\n");						//7
        numberOfCompleteEdges(graph, n);	//8



        for (int i = 1; i <= n; i++) {
            delete graph[i];
        }
        delete[] graph;
    }


}

