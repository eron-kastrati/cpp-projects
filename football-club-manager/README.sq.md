# Menaxhimi i një klubi futbolli

*[English](README.md)*

Program në C++ për një klub të vogël futbolli. Shton lojtarë, ndeshje dhe trajnerin, dhe programi nxjerr përmbledhjen e sezonit. Të dhënat ruhen në skedarë teksti, prandaj i gjen aty edhe herën tjetër.

E kam bërë për lëndën Programimi i Orientuar në Objekte në Universitetin e Evropës Juglindore, prej prillit deri në qershor 2026. Në dhjetor 2026 iu ktheva dhe rregullova problemet që janë më poshtë.

## Çfarë bën

- Shton lojtarë me moshë, numër, pozicion, gola, asistime dhe ndeshje
- Shton rezultatet e ndeshjeve
- Cakton trajnerin e klubit
- Tregon golat dhe asistimet gjithsej, si dhe fitoret, barazimet dhe humbjet

## Si është ndërtuar

| Klasa | Për çka shërben |
| --- | --- |
| `Personi` | Klasë abstrakte me emër dhe moshë |
| `Lojtari`, `Trajneri` | Trashëgojnë nga `Personi` dhe e rishkruajnë `printo()` |
| `Statistika` | Golat, asistimet dhe ndeshjet, brenda çdo lojtari |
| `Ndeshja` | Një ndeshje, shfaqet me operatorin `<<` |
| `Klubi` | I mban të gjitha në vektorë, i ruan dhe i lexon nga skedarët |

## Si ta nisësh

Duhet një kompajler me C++11 ose më të ri.

```
g++ -std=c++11 main.cpp Klubi.cpp -o klubi
```

Pastaj hap `klubi.exe` në Windows, ose `./klubi` në Linux dhe macOS.

## Çfarë rregullova më vonë

- **Emrat e plotë e bllokonin programin.** Versioni i parë i lexonte emrat me `cin >>`, që ndalet te hapësira. Po të shkruaje "Arta Krasniqi", menuja përsëritej pa fund dhe skedari mbushej me të dhëna të pavlefshme. Tani lexohet i gjithë rreshti.
- **Shkronjat në vend të numrave** e shkaktonin të njëjtin problem. Tani programi pyet përsëri.
- **Vlerat në skedarë ndaheshin me hapësirë**, prandaj një emër me hapësirë nuk lexohej dot. Tani ndahen me `;`.
- **Trajneri ishte i shkruar në kod.** Tani ndryshohet nga menuja dhe ruhet.

## Çfarë mungon

Ende nuk mund ta ndryshosh ose ta fshish një lojtar, dhe programi punon vetëm me një klub.
