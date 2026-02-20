##### Nume: Pogan Alexandru-Mihail
##### Grupa: 335CA

# Tema 3: Optimizare pe CPU a operațiilor pe matrici

### 1. Descriere generală
<p style="font-size:16px; text-indent:20px">În cadrul acestei teme, au fost implementate o serie de implementări ale unei serii de operații pe matrice, în vederea evidențierii diferențelor între acestea, din punct de vedere a eficienței, cu precădere a timpului de rulare, precum și a avantajelor și a dezavantajelor fiecăreia. </p>
<p style="font-size:16px; text-indent:20px">1. Implementarea neoptimizată - o implementare simplă și foarte ușor de înțeles, ca urmare a transpunerii directe a formulei de calcul în cod. Totuși, în mod evident, aceasta este și cea mai lentă din punct de vedere a rulării, după cum se poate vedea în graficele din secțiunea Detalii.
<p style="font-size:16px; text-indent:20px">2. Implementarea folosind biblioteca BLAS - această implementare are la bază folosirea unei biblioteci specializate pe calcule rapide cu matrice și vectori. După cum se va analiza ulterior, aceasta este cea mai rapidă.
<p style="font-size:16px; text-indent:20px">3. Implementarea optimizată - o versiune de cod, care a pornit de la codul implementării neoptimizate, unde au fost făcute atât optimizări, de la accesări de vectori la lucrul cu cache, cât și optimizări matematice, care nu afectează complexitatea temporală a secvenței de cod.

### 2. Explicații pentru codul prezent

<p style="font-size:16px; text-indent:20px">1. Implementarea folosind BLAS - pentru început, mi-am separat operațiile în trei tipuri:

a. Operații de matrice cu vectori, cu funcția specifică cblas_dgemv.

b. Operații de matrice cu matrice, cu funcția specifică cblas_dgemm.

c. Operația unică de incrementare, cu funcția specifică cblas_daxpy.

<p style="font-size:16px; text-indent:20px"> Ulterior, am folosit funcțiile descoperite, folosind documentația în principiu [1], precum și Stack Overflow, pentru a determina cum se setează primul parametru pentru functiile cblas_dgemv si cblas_dgemm.

<a href="https://www.netlib.org/lapack/explore-html/de/d6a/group__blas__top.html"> Link documentație </a>

<p style="font-size:16px; text-indent:20px">2. Implementarea neoptimizată - am implementat eu funcții separate, pentru tipurile de înmulțiri enunțate în cadrul descrierii primei implementări, precum și pentru calcului matricii transpuse. Apoi, am luat fiecare instrucțiune din blocul de instrucțiuni de pe ocw. Pentru operațiile matrice-matrice, am transpus formula aferentă, într-o funcție, care folosește matrici vectorizate(date ca schelet), în timp ce pentru operațiile matrice-vector, am eliminat for-ul din mijloc, căci acesta depindea de dimensiunea specifică celei de a doua matrici, care în acest caz este 1.
<p style="font-size:16px; text-indent:20px">3. Implementarea optimizată - am pornit de la varianta neoptimizată, unde am modificat formula aferentă operațiunii, astfel încât să pot calcula mai eficient din punct de vedere hardware înmulțirile de tip A * Bt, unde Bt reprezintă transpusa matricei B, ajungând la următoarea formulă de calcul:

```c
rezultat[i][j] += a[i][k] * a[j][k]
```

<p style="font-size:16px; text-indent:20px">Această formulă se dovedește eficientă, întrucât lucreaza direct cu linii de matrice, nu cu coloane, ca în cazul formulei de bază, fapt pentru care se folosește mai inteligent de cache, căci, limbajul C fiind un limbaj de tip row-major, salveaz liniile matricei în cache rând pe rând.
<p style="font-size:16px; text-indent:20px">Motivația acestei optimizări este dată de faptul că specificul secvenței de cod este prezența preponderentă a operațiilor dintre o matrice și o altă matrice transpusă, în acest caz formula oricum schimbându-se puțin.
<p style="font-size:16px; text-indent:20px">De asemenea, am mai optimizat inclusiv accesul la vectori, pentru toate funcțiile din fișierul de cod, dar și variabilele constante, folosind tehnicile studiate la laborator.
<p style="font-size:16px; text-indent:20px">Pe lângă optimizări hardware, am observat că ar fi mai eficient să sparg a doua instrucțiune din secvența de pe ocw, care este o înmulțire matrice la matrice în două instrucțiuni, dar care să reprezinte înmulțiri matrice la vector. Totodată, pentru a reduce numărul de instrucțiuni din blocul while, am precalculat o matrice produs dintre C, respectiv Ct, transpusa matricii C, pentru care am dedicat o funcție separată, supusă și ea optimizărilor de mai devreme, dar care calculează doar o jumătate de matrice, întrucât din punct de vedere matematic, oricare ar fi o matrice C, produsul C * Ct este o matrice simetrică față de diagonala principală.

### 3. Analiza comparativă a implementărilor

![alt text](grafice/grafic_timp_rulare_per_ansablu.png)

<p style="font-size:16px; text-indent:20px"> Acest grafic confirmă observația făcută în cadrul secțiunii Descriere generală, legată de performanțele temporale ale fiecărei implementări, lucru firesc după părerea mea, având în vedere cel puțin robostețea funcțiilor implementate în biblioteca BLAS, precum și a multitudinii de parametri necesari, pentru a putea acoperi diverse situații. Urmează să adaug câte un grafic pentru fiecare versiune optimizată a codului, pentru a ține un jurnal tehnic, dar și pentru a putea înțelege mai ușor proiectul, retrospectiv.


<p style="font-size:16px; text-indent:20px"><b>Menționez faptul că aceste grafice au fost obținute ca urmare a preluării datelor din următorul tabel</b>

![alt text](grafice/tabel_timp_final.png)

### 3.1 Prima optimizare - optimizare matematică a instrucțiunilor
<p style="font-size:16px; text-indent:20px"> În cadrul acestei optimizări, am remarcat faptul că se poate înlocui a doua instrucțiune din secvența de instrucțiuni, care în
speță reprezintă o înmulțire între două matrice, cu două înmulțiri de tip matrice cu vector. Astfel, am calculat întâi produsul dintre matricea A și vectorul x, urmând apoi produsul dintre matricea Ct, respectiv vectorul produs, Ax.

<p style="font-size:16px; text-indent:20px"> De asemenea, am remarcat faptul că se poate precalcula produsul C * Ct, două matrice, pentru ca rezultatul său să fie folosit în blocul while. Astfel, în loc să am două instrucțiuni în acel bloc, rămân cu o instrucțiune tip produs matrice cu vector.

<p style="font-size:16px; text-indent:20px"> De aici, am remarcat că nu mai există nevoia de a calcula produsul dintre două matrice oarecare, toate aceste produse în cadrul codului final având al doilea termen, o matrice transpusă. Din acest motiv, am eliminat nevoia de a transpune matricea, înainte de folosirea sa în cadrul înmulțirilor, în timp ce formula de bază a înmulțirii am modificat-o, noua formulă fiind mai eficientă cu memoria de tip cache, având în vedere stocarea matricilor pe linii în memoria respectivă.

<p style="font-size:16px; text-indent:20px"> Mai jos, am atașat timpii de rulare a programului, cu primele optimizări. Se observă o majoră micșorare a timpului de rulare, doar folosind niște artificii de caching și matematice.

![alt text](grafice/first_optimization.png)

### 3.2 A doua optimizare - optimizarea constantelor din bucle
<p style="font-size:16px; text-indent:20px"> În urmare setării constantelor din bucle să fie așezate în registre, s-a produs o ușoară scădere a timpului de rulare.

![alt text](grafice/second_optimization.png)

### 3.3 A treia optimizare - optimizarea accesului la vectori
<p style="font-size:16px; text-indent:20px"> Aici, am redus numărul de operații necesare pentru ca un compilator să poată calcula adresele de acces ale vectorilor și matricelor, lucru observat ca urmare a rulării tool-ului cachegrind, prin I ref-uri și D ref-uri. Ca timp, nu am constatat diferențe notabile.

![alt text](grafice/third_optimization.png)

### 3.4 A patra optimizare - optimizarea cache-ului folosind BMM(Blocked matrix multiplication)
<p style="font-size:16px; text-indent:20px"> Aici, am modificat funcția comp_matrix_matrix_multiplication, folosind Blocked Matrix Multiplication, în forma de la laborator. Am setat dimensiunea matricii block, deocamdată la 100.

![alt text](grafice/fourth_optimization.png)

### 3.5 A cincea optimizare - optimizarea memoriei folosind loop unrolling
<p style="font-size:16px; text-indent:20px"> În mai multe funcții de multiplicare a blocurilor de date, am implementat loop unrolling. Am luat niște valori mici, în acest caz 4, respectiv 5 pași. M-am mai jucat puțin cu acest parametru de salt, însă pentru anumite numere, programul nu mai funcționa. Oricum, această optimizare a scăzut timpul de rulare la sub 4 secunde pe haswell.

![alt text](grafice/final_optimization.png)

### Concluzii
Mai jos, am atașat o analiză vizuală comparativă pentru toate optimizările aplicate.

![alt text](grafice/sumarizare.png)

### 4. Analiza fișierelor generate de cachegrind
### 4.1 Comparații ilustrative a parametrilor specifici cache-ului
![alt text](grafice/iref.png)

![alt text](grafice/dref.png)

![alt text](grafice/branches.png)

### 4.2 Descriere generală
<p style="font-size:16px; text-indent:20px">Din fișierele generate de cachegrind, observ că implementarea folosind BLAS folosește cele mai puține accesări indirecte ale vectorilor, prin intermediul pointerilor/indecșilor, având totuși un procent mai mare de rată de miss D1, comparativ cu celelalte implementări.
<p style="font-size:16px; text-indent:20px"> Pe de altă parte, implementarea neoptimizată folosește cele mai multe accesări directe și indirecte, precum și branch-uri, având inclusiv un cache miss mare, de 3.1% pentru operații de citire. De asemenea, branch miss-ul este la fel ca in cazul implementării optimizate.
<p style="font-size:16px; text-indent:20px"> În cazul implementării optimizate, cele mai notabile diferențe apar la nivelul operațiilor cu date de nivel 1, ca urmare a gestionării atente a cache-ului, descrisă inclusiv în cadrul secțiunii Explicații pentru codul prezent, precum și a optimizării variabilelor constante din cadrul buclelor și a accesului la vectori, lucru care reduce semnificativ accesările indirecte și directe. Urmează niște grafice sugestive și pentru acești parametri.

### 5. Prompt-uri folosite
<p style="font-size:16px; text-indent:20px"> În cadrul acestei teme, am folosit un prompt, dând un cod optimizat matematic, pentru a afla eventualele sugestii legate de noi optimizări.

```
Prompt: From this code, i would like to add a new optimization. Can you tell me some suggestions?
```

```
Answer: Thanks for sharing your current implementation. It's already using several optimization techniques, including:

Matrix transpose to improve cache locality.

Reuse of computed values to reduce redundant operations.

Structured memory management.

Now, let me suggest additional optimizations that can further improve performance:

1. Use Blocked Matrix Multiplication (BBM) in comp_matrix_matrix_multiplication
Currently, you're using a naive triple loop. As discussed, you can restructure this using blocking to reduce cache misses.

Modify comp_matrix_matrix_multiplication() like this:
```

```c
#define BLOCK_SIZE 64  // Tune based on L1/L2 cache size

void comp_matrix_matrix_multiplication(int N, double *A, double *B, double **result) {
    double *C = *result;

    for (int ii = 0; ii < N; ii += BLOCK_SIZE)
        for (int jj = 0; jj < N; jj += BLOCK_SIZE)
            for (int kk = 0; kk < N; kk += BLOCK_SIZE)
                for (int i = ii; i < ii + BLOCK_SIZE && i < N; i++)
                    for (int k = kk; k < kk + BLOCK_SIZE && k < N; k++) {
                        double a_ik = A[i * N + k];
                        for (int j = jj; j < jj + BLOCK_SIZE && j < N; j++)
                            C[i * N + j] += a_ik * B[k * N + j];
                    }
}
```

<p style="font-size:16px; text-indent:20px"> Din observațiile obținute prin prompting, observ că structura algoritmului Blocked Matrix Multiplication ține cont inclusiv de cazul în care dimensiunea blocului nu divide dimensiunea matricii. Am testat totuși acest cod cu mai multe valori ale dimensiunii, neînregistrând progrese semnificative, motiv pentru care am rămas la versiunea de la laborator, cu o dimensiune multiplu de 50.

```
2. Loop Unrolling in Critical Loops
Unroll inner loops manually or with compiler hints (#pragma unroll). This reduces overhead and helps vectorization.

Example inside compute_matrix_vector_multiplication():
```

```c
for (int i = 0; i < N; i++) {
    int j = 0;
    for (; j + 3 < N; j += 4) {
        res[i * N + j]     = A[i * N + j]     * B[j];
        res[i * N + j + 1] = A[i * N + j + 1] * B[j + 1];
        res[i * N + j + 2] = A[i * N + j + 2] * B[j + 2];
        res[i * N + j + 3] = A[i * N + j + 3] * B[j + 3];
    }
    for (; j < N; j++) {
        res[i * N + j] = A[i * N + j] * B[j];
    }
}
```

<p style="font-size:16px; text-indent:20px"> Această optimizare a fost într-adevăr bine venită, ca urmare a progreselor obținute, deduse din graficile de mai sus. Totuși, am testat și cu valori mai mari decât 4, rămânând la 5, cea mai mare valoare pentru care se înregistrau timpi mai buni, dar nu se bloca codul cumva. De asemenea, n-am lăsat codul în această stare, cu accesări de memorie bazate pe înmulțiri excesive

### 6. Încheiere
<p style="font-size:16px; text-indent:20px"> Ca o concluzie, pot afirma faptul că o optimizare atentă a resurselor, dar și a logicii programelor, neafectând complexitatea algoritmică temporală, poate produce diferențe foarte mari în realitate. Totodată, ca o adăugire, am observat că ultimul loop ridică la puterea N, o matrice produs a unei matrice C, cu matricea C transpusă. (răspuns la ultima întrebare de pe ocw).