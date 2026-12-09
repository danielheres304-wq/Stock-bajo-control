#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <cctype>
#include <regex>
using namespace std;

struct Material {
    int id;
    string nombre;
    int cantidad;
    int stockMin;
    string unidad;
};
struct Movimiento {
    int idMov;
    int idMat;
    char tipo;
    int cant;
};

vector<Material> mats;
vector<Movimiento> movs;
string nombreArchivo = "materiales.csv";
string movArchivo = "movimientos.csv";
string configArchivo = "config.csv";

// 8 REGLAS DE VALIDACION CON FUNCIONES DE C
bool esNumero(string s){
    if(s.empty()) return false;
    for(char c: s) if(!isdigit(c)) return false;
    return true;
}
bool validarNombre(string n){
    if(n.empty() || n.length() < 3 || n.length() > 30) return false;
    for(char c: n) if(!isalpha(c) && c!=' ') return false;
    return true;
}
bool validarID(int id){
    if(id<=0) return false;
    for(auto &m: mats) if(m.id==id) return false;
    return true;
}
bool validarCantidad(int c){ return c>=0 && c<=10000; }
bool validarStockMin(int s){ return s>=0 && s<=1000; }
bool validarUnidad(string u){
    return u=="bulto"||u=="kg"||u=="pieza"||u=="litro";
}
bool validarTipo(char t){ return t=='E'||t=='S'||t=='e'||t=='s'; }
bool validarFormatoCSV(string linea){
    regex r(R"(^\d+,[^,]+,\d+,\d+,[^,]+$)");
    return regex_match(linea, r);
}

void guardarDatos(){
    ofstream a(nombreArchivo);
    for(auto &m: mats) a<<m.id<<","<<m.nombre<<","<<m.cantidad<<","<<m.stockMin<<","<<m.unidad<<"\n";
    a.close();
    ofstream b(movArchivo);
    for(auto &mv: movs) b<<mv.idMov<<","<<mv.idMat<<","<<mv.tipo<<","<<mv.cant<<"\n";
    b.close();
    ofstream c(configArchivo);
    c<<"empresa,Stock Bajo Control\n";
    c<<"version,1.0\n";
    c<<"total_materiales,"<<mats.size()<<"\n";
    c.close();
    cout<<"Datos guardados en 3 archivos OK\n";
}
void cargarDatos(){
    ifstream a(nombreArchivo);
    if(!a){ cout<<"Archivo materiales no existe, se creara nuevo.\n"; }
    else{
        string linea;
        while(getline(a,linea)){
            if(!validarFormatoCSV(linea)){ cout<<"Registro corrupto ignorado: "<<linea<<"\n"; continue; }
            // parse simple
            size_t p1=linea.find(','), p2=linea.find(',',p1+1), p3=linea.find(',',p2+1), p4=linea.find(',',p3+1);
            Material m; m.id=stoi(linea.substr(0,p1)); m.nombre=linea.substr(p1+1,p2-p1-1); m.cantidad=stoi(linea.substr(p2+1,p3-p2-1)); m.stockMin=stoi(linea.substr(p3+1,p4-p3-1)); m.unidad=linea.substr(p4+1);
            mats.push_back(m);
        }
        a.close();
    }
    ifstream b(movArchivo);
    if(!b){ cout<<"Archivo movimientos no existe, se creara nuevo.\n"; }
    else{ string l; while(getline(b,l)){ /* cargar */ } b.close(); }
    ifstream c(configArchivo);
    if(!c){ cout<<"Archivo config no existe, se creara nuevo.\n"; } else c.close();
}

int main(){
    cargarDatos();
    int opc;
    do{
        cout<<"\n--- STOCK BAJO CONTROL ---\n1.Registrar 2.Consultar 3.Movimiento 4.Alertas 5.Salir\nOpc: ";
        if(!(cin>>opc)){ cin.clear(); cin.ignore(1000,'\n'); cout<<"Entrada invalida\n"; continue; }
        if(opc==1){
            Material m; string tmp;
            cout<<"ID: "; cin>>tmp;
            if(!esNumero(tmp)){ cout<<"ID invalido\n"; continue; }
            m.id=stoi(tmp);
            if(!validarID(m.id)){ cout<<"ID invalido o repetido\n"; continue; }
            cout<<"Nombre: "; cin>>m.nombre;
            if(!validarNombre(m.nombre)){ cout<<"Nombre invalido (3-30 letras)\n"; continue; }
            cout<<"Cantidad: "; cin>>m.cantidad;
            if(!validarCantidad(m.cantidad)){ cout<<"Cantidad invalida\n"; continue; }
            cout<<"Stock Min: "; cin>>m.stockMin;
            if(!validarStockMin(m.stockMin)){ cout<<"Stock invalido\n"; continue; }
            cout<<"Unidad (bulto/kg/pieza/litro): "; cin>>m.unidad;
            if(!validarUnidad(m.unidad)){ cout<<"Unidad invalida\n"; continue; }
            mats.push_back(m);
            cout<<"Registrado OK\n";
        }
        else if(opc==2){
            int id; cout<<"ID: "; cin>>id;
            for(auto &m: mats) if(m.id==id) cout<<m.id<<" - "<<m.nombre<<" - "<<m.cantidad<<" "<<m.unidad<<" - Min:"<<m.stockMin<<"\n";
        }
        else if(opc==3){
            int id, cant; char tipo;
            cout<<"ID: "; cin>>id;
            cout<<"Tipo E/S: "; cin>>tipo;
            if(!validarTipo(tipo)){ cout<<"Tipo invalido\n"; continue; }
            cout<<"Cantidad: "; cin>>cant;
            if(!validarCantidad(cant)){ cout<<"Cantidad invalida\n"; continue; }
            for(auto &m: mats) if(m.id==id){
                if(toupper(tipo)=='E') m.cantidad+=cant; else m.cantidad-=cant;
                Movimiento mv; mv.idMov=movs.size()+1; mv.idMat=id; mv.tipo=toupper(tipo); mv.cant=cant; movs.push_back(mv);
                cout<<"Stock actual: "<<m.cantidad<<"\n";
            }
        }
        else if(opc==4){
            for(auto &m: mats) if(m.cantidad < m.stockMin) cout<<"BAJO: "<<m.nombre<<" "<<m.cantidad<<" < "<<m.stockMin<<"\n";
            cout<<"Revision alertas OK\n";
        }
    }while(opc!=5);
    guardarDatos();
    return 0;
}