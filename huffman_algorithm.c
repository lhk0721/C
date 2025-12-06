#include <stdio.h>
#include <stdlib.h>

// node
typedef struct nodetype{
    char symbol; //문자저장
    int frequency; //빈도
    struct nodetype* left; //LC
    struct nodetype* right; //RC
}Node;

Node* createNode(char symbol, int frequency){
    Node* node = (Node*)malloc(sizeof(Node));
    
    node -> symbol = symbol;
    node -> frequency = frequency;
    
    node -> left = NULL;
    node -> right = NULL;
    
    return node;
}

//priority queue
typedef struct {
    Node** heap; //Node* 배열
    int size; //PQ현재 용량
    int capacity; //PQ 최대용량
} MinHeap;

//priority queue-메모리 할당 및 초기화
MinHeap* createMinHeap(int capacity){
    MinHeap* h = (MinHeap*)malloc(sizeof(MinHeap));
    
    h -> heap = (Node**)malloc(sizeof(Node*) * (capacity+1));
    h -> size = 0;
    h -> capacity = capacity;
    return h;
}

//priority queue-swap 보조함수
void swap (Node** a, Node** b){
    Node* temp = *a;
    *a = *b;
    *b = temp;
}

//priority queue-힙 규칙을 유지하며 삽입
void insertMinHeap(MinHeap*h, Node* x){
    int i;
    h -> size++;
    i = h -> size;
    h -> heap[i] = x;

    while (
            i > 1 
            && 
            h -> heap[i] -> frequency 
            < 
            h -> heap[i/2] ->frequency
        ){

        // Node* temp = h -> heap[i];
        // h -> heap[i] = h->heap[i/2];
        // h -> heap[i/2] = temp;
        swap(&h -> heap[i],&h->heap[i/2]);

        i = i/2;
    }
}
//priority queue-가장 작은 frequency 노드 삭제
Node* removeMin(MinHeap* h){
    if (h -> size == 0) return NULL;

    Node* minNode = h -> heap[1]; //최솟값 노드저장
    Node* lastNode = h -> heap[h -> size]; //마지막값
    h -> size--; // 힙 크기 감소

    int parent = 1;
    int child = 2;

    //부모가 더 작은 frequency를 가지도록 자리 조정
    while (child <= h ->size){
        //오른쪽 있고 더 작을때 이동
        if(
            child < h -> size 
            && 
            h ->heap[child] -> frequency 
            > 
            h -> heap[child + 1] -> frequency){
                child++;
            }
        //자리 찾으면 중단
        if (
            lastNode -> frequency
            <= 
            h->heap[child] -> frequency
        ){
            break;
        }
        
        
        // 부모자리에 작은 자식
        h -> heap[parent] = h -> heap[child];
        parent = child;
        child = child * 2;
    }
        
    // 마지막 위치 배치
    h -> heap[parent] = lastNode;
    return minNode;    
}



//build-허프만트리 생성
Node* buildHuffmanTree(char symbols[], int freq[], int n){
    MinHeap* PQ = createMinHeap(n);

    //모든문자노드 PQ에 삽입
    for(int i = 0; i < n; i++){
        insertMinHeap(PQ, createNode(symbols[i], freq[i]));
    }
    Node *p, *q, *r;

    //하나 남을때까지
    for(int i = 1; i <= n-1; i++){
        p = removeMin(PQ); //가장 작은
        q = removeMin(PQ); //두번째로 작은

        //새 부모 노드 생성
        r = createNode('\0', p ->frequency + q -> frequency);
        r ->left = p;
        r ->right = q;

        //PQ에삽입
        insertMinHeap(PQ, r);
    }
    return removeMin(PQ);
}

//printcodes-dft
void dft(Node* root, int code[], int depth){
    if(root == NULL){return;};

    //리프 출력
    if(
        root -> left == NULL 
        &&
        root -> right == NULL
    ){
        printf("%c: ", root -> symbol);
        for(int i = 0; i<depth; i++){
            printf("%d", code[i]);
        }
        printf("\n");
        return;
    }
    // left -> 0
    if(root -> left != NULL){
        code[depth] = 0;
        dft(root -> left, code, depth + 1);
    }
    // right -> 1
    if(root ->right != NULL){
        code[depth] = 1;
        dft(root -> right, code, depth + 1);
    }
}
//printcodes-print-root
void printCodes(Node* root){
    int code[100];
    dft(root, code, 0);
}

int main(){
    char symbols[] = {'A','B','C','D','E','F'};
    int freq[] = {45, 23, 12, 16, 5, 9};
    int n = sizeof(symbols) / sizeof(symbols[0]);

    Node* root = buildHuffmanTree(symbols, freq, n);

    printf("생성된 허프만 코드: \n");
    printCodes(root);
    return 0;
}