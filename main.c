#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAX 1000
#define CAPASITY 50

typedef struct {
    int id;
    int weight;
    int profit;
    int prio;
}Cargo;

long long cmpCount=0;
long long swapCount=0;

double nowMs() {
#ifdef _WIN32
    LARGE_INTEGER f,c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart*1000.0/(double)f.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC,&ts);
    return ts.tv_sec*1000.0+ts.tv_nsec/1e6;
#endif
}

void resetCounts() {
    cmpCount=0;
    swapCount=0;
}

Cargo cargos[]={
        {1008, 10, 600,  3},
        {1003, 20, 1000, 5},
        {1005, 30, 1200, 2},
        {1001, 15, 750,  4},
        {1010, 25, 900,  1},
        {1002, 5,  350,  5},
        {1009, 40, 1500, 3},
        {1004, 12, 550,  2},
        {1007, 18, 800,  4},
        {1006, 8,  400,  1}
};

void copyArray(Cargo src[],Cargo dst[],int n) {
    for (int i=0;i<n;i++) {
        dst[i]=src[i];
    }
}

//---------------------Sort-------------------------------------------------------

void bubbleSort(Cargo kargo[],int n) {
    for (int i=0;i<n;i++) {
        int flag=1;
        for (int j = 0; j < n - i - 1; j++) {
            cmpCount++;
            if (kargo[j].weight>kargo[j+1].weight) {
                Cargo temp = kargo[j];
                kargo[j] = kargo[j + 1];
                kargo[j+1] = temp;
                swapCount++;
                flag = 0;
            }
        }
        if (flag)
            return;
    }
    return;
}

void selectionSort(Cargo kargo[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            cmpCount++;
            if (kargo[j].weight < kargo[min].weight) {
                min = j;
            }
        }
        if (min != i) {
            Cargo temp = kargo[i];
            kargo[i] = kargo[min];
            kargo[min] = temp;
            swapCount++;
        }
    }
}

void insertionSort(Cargo kargo[], int n) {
    for (int i=1;i<n;i++) {
        Cargo key=kargo[i];
        int j=i-1;

        while (j>=0) {
            cmpCount++;
            if (key.weight<kargo[j].weight) {
                kargo[j+1]=kargo[j];
                swapCount++;
                j--;
            }
            else {
                break;
            }
        }
        kargo[j+1]=key;
    }
}

void merge(Cargo kargo[],int low,int mid,int high) {
    int i=low;
    int j=mid+1;
    int k=0;
    Cargo temp[high-low+1];

    while (i<=mid && j<=high) {
        cmpCount++;
        if (kargo[j].weight< kargo[i].weight) {
            temp[k]=kargo[j];
            j++;
            k++;
        }
        else {
            temp[k]=kargo[i];
            i++;
            k++;
        }
        swapCount++;
    }

    while (i<=mid) {
        temp[k]=kargo[i];
        i++;
        k++;
        swapCount++;
    }
    while (j<=high) {
        temp[k]=kargo[j];
        j++;
        k++;
        swapCount++;
    }

    for (int p=0;p<k;p++) {
        kargo[p+low]=temp[p];
    }

}

void mergeSort(Cargo kargo[],int low,int high) {
    int mid=(low+high)/2;
    if (low<high) {
        mergeSort(kargo,low,mid);
        mergeSort(kargo,mid+1,high);

        merge(kargo,low,mid,high);
    }
    else
        return;
}


void heapify(Cargo kargo[],int n,int i) {
    int largest=i;
    int left=2*i+1;
    int right=2*i+2;

    if (left<n) {
        cmpCount++;
        if (kargo[left].weight>kargo[largest].weight) {
            largest=left;
        }
    }
    if (right<n) {
        cmpCount++;
        if (kargo[largest].weight<kargo[right].weight) {
            largest=right;
        }
    }

    if (largest!=i){
        Cargo temp=kargo[i];
        kargo[i]=kargo[largest];
        kargo[largest]=temp;
        swapCount++;
        heapify(kargo,n,largest);
    }


}

void heapSort(Cargo kargo[],int n) {
    for (int i=n/2-1;i>=0;i--) {
        heapify(kargo,n,i);
    }
    for (int i=n-1;i>0;i--) {
        Cargo temp=kargo[i];
        kargo[i]=kargo[0];
        kargo[0]=temp;
        swapCount++;

        heapify(kargo,i,0);
    }

}

int partititon(Cargo kargo[],int low,int high) {
    //pivot median of 3

    int mid=low+(high-low)/2;

    cmpCount++;
    if (kargo[low].weight>kargo[mid].weight) {
        Cargo temp=kargo[low];
        kargo[low]=kargo[mid];
        kargo[mid]=temp;
        swapCount++;
    }
    cmpCount++;
    if (kargo[low].weight>kargo[high].weight) {
        Cargo temp=kargo[low];
        kargo[low]=kargo[high];
        kargo[high]=temp;
        swapCount++;
    }
    cmpCount++;
    if (kargo[mid].weight>kargo[high].weight) {
        Cargo temp=kargo[high];
        kargo[high]=kargo[mid];
        kargo[mid]=temp;
        swapCount++;
    }

    Cargo temp=kargo[high];
    kargo[high]=kargo[mid];
    kargo[mid]=temp;
    swapCount++;
    //midi sona attık
    Cargo pivot=kargo[high];
    int i=low;

    for (int j=low;j<high;j++) {
        cmpCount++;
        if (kargo[j].weight<pivot.weight) {
            Cargo temp=kargo[j];
            kargo[j]=kargo[i];
            kargo[i]=temp;
            swapCount++;
            i++;
        }
    }

    temp=kargo[high];
    kargo[high]=kargo[i];
    kargo[i]=temp;
    swapCount++;

    return i;
}
void quickSort(Cargo kargo[],int low,int high) {
    if (low<high) {
        int pivot=partititon(kargo,low,high);

        quickSort(kargo,low,pivot-1);
        quickSort(kargo,pivot+1,high);
    }
    else
        return;
}


//-----------------------------Search-----------------------------------------------
// Karsilastirma sayaci: aranan anahtarin bir kaydin ID'si ile her karsilastirilmasi 1 sayilir.
long long searchCmp=0;

int cmpId(Cargo c,int key) {
    searchCmp++;
    if (c.id<key) return -1;
    if (c.id>key) return 1;
    return 0;
}

// Arama on islemi: ID'ye gore artan siralama (insertion sort)
void sortById(Cargo kargo[],int n) {
    for (int i=1;i<n;i++) {
        Cargo key=kargo[i];
        int j=i-1;
        while (j>=0 && kargo[j].id>key.id) {
            kargo[j+1]=kargo[j];
            j--;
        }
        kargo[j+1]=key;
    }
}

int linearS(Cargo kargo[],int n,int key) {
    for (int i=0;i<n;i++) {
        if (cmpId(kargo[i],key)==0)
            return i;
    }
    return -1;
}

// Alt orta indis: mid = low + (high-low)/2
int binaryS(Cargo kargo[],int low,int high,int key) {
    while (low<=high) {
        int mid=low+(high-low)/2;
        int c=cmpId(kargo[mid],key);
        if (c==0) return mid;
        if (c<0) low=mid+1;
        else high=mid-1;
    }
    return -1;
}

int jumpS(Cargo kargo[],int n,int key) {
    if (n<=0) return -1;
    int step=(int)sqrt(n);
    if (step<1) step=1;
    int prev=0;
    int curr=step;
    // blok sonlarini kontrol et
    while (cmpId(kargo[(curr<n?curr:n)-1],key)<0) {
        prev=curr;
        curr+=step;
        if (prev>=n) return -1;
    }
    int end=(curr<n)?curr:n;
    for (int i=prev;i<end;i++) {
        int c=cmpId(kargo[i],key);
        if (c==0) return i;
        if (c>0) return -1;
    }
    return -1;
}

int exponentialS(Cargo kargo[],int n,int key) {
    if (n<=0) return -1;
    if (cmpId(kargo[0],key)==0) return 0;
    int i=1;
    while (i<n && cmpId(kargo[i],key)<=0) {
        i=i*2;
    }
    int high=(i<n)?i:n-1;
    return binaryS(kargo,i/2,high,key);
}

int interpolationS(Cargo kargo[],int low,int high,int key) {
    while (low<=high && cmpId(kargo[low],key)<=0 && cmpId(kargo[high],key)>=0) {
        if (kargo[high].id==kargo[low].id) {
            if (cmpId(kargo[low],key)==0) return low;
            return -1;
        }
        int pos=low+(int)(((double)(high-low)/(kargo[high].id-kargo[low].id))*(key-kargo[low].id));
        int c=cmpId(kargo[pos],key);
        if (c==0) return pos;
        if (c<0) low=pos+1;
        else high=pos-1;
    }
    return -1;
}
//---------------------------H-PQ-------------------------------------------------
Cargo heap[MAX];
int heapSize=0;

int isEmpty() {
    return heapSize==0;
}

int size() {
    return heapSize;
}

void insert(Cargo cargo) {
    if (heapSize>=MAX) {
        printf("Heap dolu!\n");
        return;
    }
    int i=heapSize;
    heap[i]=cargo;
    heapSize++;
    while (i>0) {
        int parent=(i-1)/2;
        if (heap[i].prio>heap[parent].prio || (heap[i].prio==heap[parent].prio && heap[i].id<heap[parent].id)) {
            Cargo temp=heap[i];
            heap[i]=heap[parent];
            heap[parent]=temp;
            i=parent;
        }
        else {
            break;
        }
    }
}

Cargo delMax() {
    Cargo empty={-1,-1,-1,-1};
    if (isEmpty()) {
        printf("Heap bos!\n");
        return empty;
    }
    Cargo maxItem=heap[0];
    heapSize--;
    heap[0]=heap[heapSize];
    int i=0;
    while (2*i+1<heapSize) {
        int left=2*i+1;
        int right=2*i+2;
        int largest=left;
        if (right<heapSize && (heap[right].prio>heap[left].prio || (heap[right].prio==heap[left].prio && heap[right].id<heap[left].id))) {
            largest=right;
        }
        if (heap[largest].prio>heap[i].prio || (heap[largest].prio==heap[i].prio && heap[largest].id<heap[i].id)) {
            Cargo temp=heap[i];
            heap[i]=heap[largest];
            heap[largest]=temp;
            i=largest;
        }
        else {
            break;
        }
    }
    return maxItem;
}

Cargo max() {
    Cargo empty={-1,-1,-1,-1};
    if (isEmpty()) {
        printf("Heap bos!\n");
        return empty;
    }
    return heap[0];
}



//----------------------------------------------------------------------------
double fractionalKnapsack(Cargo kargo[],int n,double capacity,int verbose) {
    for (int i=0;i<n-1;i++) {
        for (int j=0;j<n-i-1;j++) {
            double r1=(double)kargo[j].profit/kargo[j].weight;
            double r2=(double)kargo[j+1].profit/kargo[j+1].weight;
            if (r1<r2 || (r1==r2 && kargo[j].id>kargo[j+1].id)) {
                Cargo temp=kargo[j];
                kargo[j]=kargo[j+1];
                kargo[j+1]=temp;
            }
        }
    }
    double totalProfit=0.0;
    double usedCapacity=0.0;
    if (verbose) printf("Secilen Kargolar:\n");
    for (int i=0;i<n;i++) {
        if (capacity==0)
            break;
        if (capacity>=kargo[i].weight) {
            capacity-=kargo[i].weight;
            usedCapacity+=kargo[i].weight;
            totalProfit+=kargo[i].profit;
            if (verbose) printf("ID: %d | Alinan: %.2f kg | Gelir: %.2f TL\n",kargo[i].id,(double)kargo[i].weight,(double)kargo[i].profit);
        }
        else {
            double fraction=capacity/(double)kargo[i].weight;
            double gained=fraction*kargo[i].profit;
            usedCapacity+=capacity;
            totalProfit+=gained;
            if (verbose) printf("ID: %d | Alinan: %.2f kg (kesirli) | Gelir: %.2f TL\n",kargo[i].id,capacity,gained);
            capacity=0;
            break;
        }
    }
    if (verbose) {
        printf("Toplam Kullanilan Kapasite: %.2f kg\n",usedCapacity);
        printf("Toplam Gelir: %.2f TL\n",totalProfit);
    }
    return totalProfit;
}
//----------------------------------------------------------------------------
int maxVal(int a,int b) {
    return (a>b)?a:b;
}

int knapsack01(Cargo kargo[],int n,int W,int verbose) {
    int dp[n+1][W+1];
    for (int i=0;i<=n;i++) {
        for (int w=0;w<=W;w++) {
            if (i==0 || w==0) {
                dp[i][w]=0;
            }
            else if (kargo[i-1].weight<=w) {
                dp[i][w]=maxVal(dp[i-1][w],kargo[i-1].profit+dp[i-1][w-kargo[i-1].weight]);
            }
            else {
                dp[i][w]=dp[i-1][w];
            }
        }
    }
    if (!verbose) return dp[n][W];
    int w=W;
    int usedCapacity=0;
    printf("Secilen Kargolar:\n");
    for (int i=n;i>0 && w>0;i--) {
        if (dp[i][w]!=dp[i-1][w]) {
            printf("ID: %d | Agirlik: %d kg | Gelir: %d TL\n",kargo[i-1].id,kargo[i-1].weight,kargo[i-1].profit);
            w-=kargo[i-1].weight;
            usedCapacity+=kargo[i-1].weight;
        }
    }
    printf("Toplam Kullanilan Kapasite: %d kg\n",usedCapacity);
    printf("Maksimum Toplam Gelir: %d TL\n",dp[n][W]);
    return dp[n][W];
}
// Bolunemeyen kargolar icin basit Greedy: birim gelire gore sirala, sigani tamamen al
int greedy01(Cargo kargo[],int n,int W,int verbose) {
    fractionalKnapsack(kargo,n,0,0); // yalnizca birim gelire gore siralama icin
    int cap=W,total=0;
    if (verbose) printf("Basit Greedy (0/1) %d kg secimi:\n",W);
    for (int i=0;i<n;i++) {
        if (kargo[i].weight<=cap) {
            cap-=kargo[i].weight;
            total+=kargo[i].profit;
            if (verbose) printf("ID: %d | Agirlik: %d kg | Gelir: %d TL\n",kargo[i].id,kargo[i].weight,kargo[i].profit);
        }
    }
    if (verbose) printf("Kullanilan: %d kg | Toplam Gelir: %d TL\n",W-cap,total);
    return total;
}

void compareKnapsack(Cargo src[],int n) {
    int caps[]={20,50,75};
    Cargo temp[MAX];
    printf("Kapasite | Fractional (TL) | 0/1 DP (TL) | Fark (TL) | Basit Greedy 0/1 (TL)\n");
    for (int c=0;c<3;c++) {
        copyArray(src,temp,n);
        double fr=fractionalKnapsack(temp,n,caps[c],0);
        copyArray(src,temp,n);
        int dp=knapsack01(temp,n,caps[c],0);
        copyArray(src,temp,n);
        int gr=greedy01(temp,n,caps[c],0);
        printf("%-8d | %15.2f | %11d | %9.2f | %d\n",caps[c],fr,dp,fr-dp,gr);
    }
    printf("\n");
    copyArray(src,temp,n);
    greedy01(temp,n,20,1);
    printf("\n0/1 DP 20 kg secimi:\n");
    copyArray(src,temp,n);
    knapsack01(temp,n,20,1);
}
//---------------------------Performance--------------------------------------

void generateRandom(Cargo kargo[],int n) {
    for (int i=0;i<n;i++) {
        kargo[i].id=1000+i;
        kargo[i].weight=rand()%1000+1;
        kargo[i].profit=(rand()%2000)+100;
        kargo[i].prio=rand()%5+1;
    }
}

void generateAscending(Cargo kargo[],int n) {
    for (int i=0;i<n;i++) {
        kargo[i].id=1000+i;
        kargo[i].weight=i+1;
        kargo[i].profit=(i+1)*10;
        kargo[i].prio=(i%5)+1;
    }
}

void generateDescending(Cargo kargo[],int n) {
    for (int i=0;i<n;i++) {
        kargo[i].id=1000+i;
        kargo[i].weight=n-i;
        kargo[i].profit=(n-i)*10;
        kargo[i].prio=(i%5)+1;
    }
}

void runTest(const char *type,Cargo base[],int n,int algId,const char *algName) {
    Cargo *copy=(Cargo*)malloc(n*sizeof(Cargo));
    double totalMs=0.0;
    long long totalCmp=0,totalSwap=0;
    int repeats=3;
    for (int r=0;r<repeats;r++) {
        copyArray(base,copy,n);
        resetCounts();
        double start=nowMs();
        if (algId==0) bubbleSort(copy,n);
        else if (algId==1) selectionSort(copy,n);
        else if (algId==2) insertionSort(copy,n);
        else if (algId==3) mergeSort(copy,0,n-1);
        else if (algId==4) quickSort(copy,0,n-1);
        else if (algId==5) heapSort(copy,n);
        double end=nowMs();
        totalMs+=end-start;
        totalCmp+=cmpCount;
        totalSwap+=swapCount;
    }
    printf("%-10s | %-14s | N=%-5d | %.4f ms | Cmp: %lld | Swap: %lld\n",
           type,algName,n,totalMs/repeats,totalCmp/repeats,totalSwap/repeats);
    free(copy);
}

void runAllPerformanceTests() {
    srand(time(NULL));
    int sizes[]={100,1000,10000};
    const char *algs[]={"Bubble Sort","Selection Sort","Insertion Sort","Merge Sort","Quick Sort","Heap Sort"};
    for (int s=0;s<3;s++) {
        int n=sizes[s];
        Cargo *base=(Cargo*)malloc(n*sizeof(Cargo));
        generateRandom(base,n);
        for (int a=0;a<6;a++) runTest("Rastgele",base,n,a,algs[a]);
        generateAscending(base,n);
        for (int a=0;a<6;a++) runTest("Artan",base,n,a,algs[a]);
        generateDescending(base,n);
        for (int a=0;a<6;a++) runTest("Ters",base,n,a,algs[a]);
        free(base);
    }
}
//----------------------------------------------------------------------------

void displayCargos(Cargo kargo[],int n) {
    printf("ID   | Weight | Profit | Prio\n");
    printf("-----------------------------\n");
    for (int i=0;i<n;i++) {
        printf("%-4d | %-6d | %-6d | %d\n",kargo[i].id,kargo[i].weight,kargo[i].profit,kargo[i].prio);
    }
}

int main(void) {
    srand(time(NULL));
    int n=sizeof(cargos)/sizeof(cargos[0]);
    Cargo activeCargos[MAX];
    int activeN=n;
    copyArray(cargos,activeCargos,n);

    int choice;
    while (1) {
        printf("\n--------------------------------------------------\n");
        printf("SMART CARGO OPTIMIZATION SYSTEM\n");
        printf("--------------------------------------------------\n");
        printf("1. Display All Cargos\n");
        printf("2. Sort Cargos\n");
        printf("3. Search Cargo by ID\n");
        printf("4. Process Priority Cargos (Max-Heap)\n");
        printf("5. Fractional Knapsack (Greedy)\n");
        printf("6. 0/1 Knapsack (Dynamic Programming)\n");
        printf("7. Algorithm Performance Analysis\n");
        printf("8. Generate Random Dataset\n");
        printf("9. Greedy vs DP Comparison (20/50/75 kg)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d",&choice)!=1) {
            while (getchar()!='\n');
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        if (choice==0) {
            printf("Exiting...\n");
            break;
        }
        else if (choice==1) {
            displayCargos(activeCargos,activeN);
        }
        else if (choice==2) {
            int sChoice;
            printf("\n1.Bubble 2.Selection 3.Insertion 4.Merge 5.Quick 6.Heap\nChoice: ");
            scanf("%d",&sChoice);
            Cargo temp[MAX];
            copyArray(activeCargos,temp,activeN);
            resetCounts();
            if (sChoice==1) bubbleSort(temp,activeN);
            else if (sChoice==2) selectionSort(temp,activeN);
            else if (sChoice==3) insertionSort(temp,activeN);
            else if (sChoice==4) mergeSort(temp,0,activeN-1);
            else if (sChoice==5) quickSort(temp,0,activeN-1);
            else if (sChoice==6) heapSort(temp,activeN);
            else {
                printf("Invalid sort choice!\n");
                continue;
            }
            displayCargos(temp,activeN);
            printf("Cmp: %lld | Swap: %lld\n",cmpCount,swapCount);
        }
        else if (choice==3) {
            int key,fChoice,idx=-1;
            printf("Enter Cargo ID: ");
            scanf("%d",&key);
            printf("1.Linear 2.Binary 3.Jump 4.Exponential 5.Interpolation\nChoice: ");
            scanf("%d",&fChoice);
            const char *names[]={"","Linear","Binary","Jump","Exponential","Interpolation"};
            if (fChoice<1 || fChoice>5) {
                printf("Invalid search choice!\n");
                continue;
            }
            Cargo temp[MAX];
            copyArray(activeCargos,temp,activeN);
            double sortMs=0.0;
            if (fChoice!=1) {            // Linear haric hepsi ID'ye gore sirali veride
                double t0=nowMs();
                sortById(temp,activeN);
                sortMs=nowMs()-t0;
            }
            searchCmp=0;
            double t1=nowMs();
            if (fChoice==1) idx=linearS(temp,activeN,key);
            else if (fChoice==2) idx=binaryS(temp,0,activeN-1,key);
            else if (fChoice==3) idx=jumpS(temp,activeN,key);
            else if (fChoice==4) idx=exponentialS(temp,activeN,key);
            else idx=interpolationS(temp,0,activeN-1,key);
            double searchMs=nowMs()-t1;
            if (idx!=-1)
                printf("Cargo Found! ID: %d | Weight: %d kg\nProfit: %d TL | Priority: %d\n",temp[idx].id,temp[idx].weight,temp[idx].profit,temp[idx].prio);
            else
                printf("Cargo not found! (ID: %d)\n",key);
            printf("%s Search: %lld comparison(s)\n",names[fChoice],searchCmp);
            if (fChoice!=1) printf("On islem (ID'ye gore siralama) suresi: %.4f ms\n",sortMs);
            printf("Arama suresi: %.4f ms\n",searchMs);
        }
        else if (choice==4) {
            heapSize=0;
            for (int i=0;i<activeN;i++) {
                insert(activeCargos[i]);
            }
            int k=(activeN<5)?activeN:5;
            printf("\nTop %d priority cargos:\n",k);
            for (int i=1;i<=k;i++) {
                Cargo c=delMax();
                printf("%d. ID:%d | Prio:%d\n",i,c.id,c.prio);
            }
            printf("Kalan eleman (size): %d\n",size());
            while (!isEmpty()) delMax();
            printf("Tum elemanlar cikarildi. isEmpty(): %d, size(): %d\n",isEmpty(),size());
            printf("Bos heap testi -> max(): ");
            max();
            printf("Bos heap testi -> delMax(): ");
            delMax();
        }
        else if (choice==5) {
            Cargo temp[MAX];
            copyArray(activeCargos,temp,activeN);
            fractionalKnapsack(temp,activeN,(double)CAPASITY,1);
        }
        else if (choice==6) {
            Cargo temp[MAX];
            copyArray(activeCargos,temp,activeN);
            knapsack01(temp,activeN,CAPASITY,1);
        }
        else if (choice==7) {
            runAllPerformanceTests();
        }
        else if (choice==8) {
            int newN;
            printf("Enter dataset size (1-%d): ",MAX);
            scanf("%d",&newN);
            if (newN<1 || newN>MAX) {
                printf("Invalid size!\n");
            }
            else {
                activeN=newN;
                generateRandom(activeCargos,activeN);
                printf("Generated %d random cargos.\n",activeN);
            }
        }
        else if (choice==9) {
            compareKnapsack(activeCargos,activeN);
        }
        else {
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}