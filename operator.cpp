#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <map>
#include <windows.h>

using namespace std;

/*
enum unit {}

class Point

class Line()

class Math() – calc area
*/
class Point{
private:
    string name;
    int y;
    int x;
public:
    Point(int xNum, int yNum, string n): x(xNum), y(yNum), name(n){}
    void enterPointX(int xNum){
        x = xNum;
    }
    void enterPointY(int yNum){
        y = yNum;
    }
    void enterPointXY(int xNum, int yNum){
        x = xNum;
        y = yNum;
    }
    int X()const {
        return x;
    }
    int Y()const {
        return y;
    }
    string getName()const {
        return name;
    }

    void printPoint()const {
        cout << "Ім'я: " << name << "   X: " << x << "   Y: " << y;
    }

    bool operator==(const Point& other) const {
        return (((x==other.X()) && (y==other.Y())) || (name==other.getName())) || ((x==other.X()) && (y==other.Y())) && (name==other.getName());
    }

};
class Line{
private:
    Point first;
    Point second;
    string name;
    float straightLength;
public:
    Line(Point f, Point s, string n): first(f), second(s), name(n) {
        int deltaY = f.Y() - s.Y();
        int deltaX = f.X() - s.X();
        int deltaX_sq = deltaX * deltaX;
        int deltaY_sq = deltaY * deltaY;
        straightLength = sqrt(deltaX_sq + deltaY_sq);
    }

    void printLine(){
        cout << "Line name: " << name << "   Length: " << straightLength << "  First point: ";
        first.printPoint();
        cout << "  Second point: ";
        second.printPoint(); 
    }

    float getL()const {
        return straightLength;
    }
    Point pointFirst()const {
        return first;
    }
    Point pointSecond()const {
        return second;
    }
    string getName()const {
        return name;
    }
    bool operator==(const Line& other) const {
        return (((first==other.pointFirst()) && (second==other.pointSecond()) && (first==other.pointSecond()) && (second==other.pointFirst())) || (name==other.getName())) || (((first==other.pointFirst()) && (second==other.pointSecond()) && (first==other.pointSecond()) && (second==other.pointFirst())) && (name==other.getName()));
    }

    // operator> | operator< | operator>= | operator<= can be added if needed
};
class Math{
private:
    vector<Line> lines;
    string name;
    float figurP;
    float figurS;
    float calculateP() {
        float perimeter = 0.0f;
        for (const auto& line : lines) {
            perimeter += line.getL();
        }
        return perimeter;
    }
    float calculateArea() {
        if (lines.empty()) return 0.0f;
        vector<Point> vertices;
        for (const auto& line : lines) {
            vertices.push_back(line.pointFirst());
        }
        int n = vertices.size();
        if (n < 3) return 0.0f;

        float sum1 = 0.0f;
        float sum2 = 0.0f;
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n; 
            sum1 += (float)vertices[i].X() * vertices[j].Y(); 
            sum2 += (float)vertices[i].Y() * vertices[j].X();
        }
        return 0.5f * abs(sum1 - sum2);
    }
public:
    Math(vector<Line> l, string n): lines(l), name(n){
        figurP = calculateP();
        figurS = calculateArea();
    }
    void printFigur(){
        cout << "Name: " << name << "   S: " << figurS << "   P: " << figurP << endl;
    }
    float getP(){
        return figurP;
    }
    float getS(){
        return figurS;
    }
    string getName()const {
        return name;
    }
};
class Display{
private:
    vector<Point> points;
    vector<Line> lines;
    vector<Math> figurs;
    void print(){
        while (true){
            system("cls");
            cout << "1.Вивести всі лінії\n2.Вивести всі точки\n3.Вивести всі фігури\n4.Відшукати лінію\n5.Відшукати точку\n6.Відшукати фігуру\n7.Вийти\n";
            char c;
            cin >> c;
            switch (c){
                case '1': printLines(); break;
                case '2': printPoints(); break;
                case '3': printFigurs(); break;
                case '4': findLine(); break;
                case '5': findPoint(); break;
                case '6': findFigur(); break;
                case '7': return;
                default: cout << "Введіть число!" << endl; system("pause"); break;
            }
        }
    }
    void findLine(){
        system("cls");
        if (lines.empty()){
            cout << "Немає жодної лінії щоб її шукати!" << endl;
            system("pause");
            return;
        }
        string name;
        cout << "Введіть ім'я лінії: ";
        cin >> name;
        int index = -1;
        for (int i = 0; i < lines.size(); i++){
            if (lines[i].getName() == name){
                index = i;
                break;
            }
        }
        if (index != -1){
            cout << "Лінія знайдена: " << endl;
            lines[index].printLine();
            cout << endl;
        } else {
            cout << "Лінія не знайдена!" << endl;
        }
        system("pause");
    }
    void findPoint(){
        system("cls");
        if (points.empty()){
            cout << "Немає жодної точки щоб її шукати!" << endl;
            system("pause");
            return;
        }
        
        string name;
        cout << "Введіть ім'я точки: ";
        cin >> name;
        int index = -1;
        for (int i = 0; i < points.size(); i++){
            if (points[i].getName() == name){
                index = i;
                break;
            }
        }
        if (index != -1){
            cout << "Точка знайдена: " << endl;
            points[index].printPoint();
            cout << endl;
        } else {
            cout << "Точка не знайдена!" << endl;
        }
        system("pause");
    }
    void findFigur(){
        system("cls");
        if (figurs.empty()){
            cout << "Немає жодної фігури щоб її шукати!" << endl;
            system("pause");
            return;
        }
        
        string name;
        cout << "Введіть ім'я фігури: ";
        cin >> name;
        vector<Math> figursSorted;
        for (int i = 0; i < figurs.size(); i++){
            if (figurs[i].getName() == name){
                figursSorted.push_back(figurs[i]);
            }
        }
        if (figursSorted.size() != 0){
            cout << "Фігури знайдені: " << endl;
            for (int i = 0; i < figursSorted.size(); i++){
                cout << i << ". ";
                figursSorted[i].printFigur();
                cout << endl;
            }
            cout << endl;
        } else {
            cout << "Фігур не знайдено!" << endl;
        }
        system("pause");
    }
    void printLines(){
        system("cls");
        for (int i = 0; i < lines.size(); i++){
            cout << i << ". ";
            lines[i].printLine();
            cout << endl;
        }
        system("pause");
    }
    void printPoints(){
        system("cls");
        for (int i = 0; i < points.size(); i++){
            cout << i << ". ";
            points[i].printPoint();
            cout << endl;
        }
        system("pause");
    }
    void printFigurs(){
        system("cls");
        for (int i = 0; i < figurs.size(); i++){
            cout << i << ". ";
            figurs[i].printFigur();
        }
        system("pause");
    }
    void addFigura(){
        if (lines.size() < 3){
            cout << "Потрібно створити хоча би 3 лінії!" << endl;
            system("pause");
            return;
        }
        vector<Line> linesF;
        for (size_t i = 0; i < lines.size(); i++){
            cout << i << ". ";
            lines[i].printLine();
            cout << endl;
        }
        string s;
        cout << "Якщо хочете вийти напишіть: Exit\n Виберіть лінію: " << endl;
        cin >> s;
        if(s[0] == 'e' || s[0] == 'E'){
            return;
        }
        int num = stoi(s);
        linesF.push_back(lines[num]);
        cout << "Лінію добавлено!" << endl;
        system("pause");
        while (true){
            system("cls");
            vector<Line> sortedLines;
            for (Line l : lines){
                if (l.pointFirst() == linesF.at(linesF.size()-1).pointSecond()){
                    bool isnt_there = true;
                    for (Line lin : linesF){
                        if(lin == l){
                            isnt_there = false;
                            break;
                        }
                    }
                    if (isnt_there){
                        sortedLines.push_back(l);
                    }
                }
            }
            if (sortedLines.empty()){
                cout << "Вибачте але ви не правильно створили лінії!" << endl;
                cout << "Треба створювати лінії щоб утворити фігуру, а не щось не понятне, одна точка до другої, друга точка до першої." << endl;
                system("pause");
                return;
            }
            
            for (size_t i = 0; i < sortedLines.size(); i++){
                cout << i << ". ";
                sortedLines[i].printLine();
                cout << endl;
            }
            cout << "Вже ліній добавлено: " << sortedLines.size() << "\nЯкщо хочете вийти або закінчення вибиріння ліній напишіть: Exit\n Виберіть лінію: " << endl;
            cin >> s;
            if(s[0] == 'e' || s[0] == 'E'){
                if (linesF.size() < 3){
                    cout << "Мінімум ліній щоб створити фігуру: 3" << endl;
                    system("pause");
                    return;
                }
                break;
            }
            int num = stoi(s);
            linesF.push_back(sortedLines[num]);
            if (linesF[0].pointFirst() == linesF[linesF.size()-1].pointSecond()){
                break;
            }
            
            cout << "Лінію добавлено!" << endl;
            system("pause");
        }
        cout << "Назвіть цю фігуру: ";
        cin >> s;
        Math m = Math(linesF, s);
        figurs.push_back(m);
        cout << "Фігуру успішно додано!\n";
        system("pause");
    }
    void addLine(){
        if(points.size() < 2){
            cout << "Потрібно створити хоча би 2 точки!" << endl;
            system("pause");
            return;
        }
        for(int i = 0; i < points.size(); i++){
            cout << i << ". ";
            points[i].printPoint();
            cout << endl;
        }
        cout << "Виберіть першу точку: ";
        int num;
        cin >> num;
        Point point1 = points[num];
        cout << "Виберіть другу точку: ";
        cin >> num;
        Point point2 = points[num];
        string name;
        cout << "Назвіть цю лінію: ";
        cin >> name;
        Line line = Line(point1, point2, name);
        for (const Line& l : lines){
            if (l == line){
                cout << "Вже є така лінія!" << endl;
                system("pause");
                return;
            }
        }
        lines.push_back(line);
        cout << "Лінію додано!" << endl;
        system("pause");
    }
    void addPoint(){
        system("cls");
        cout << "Напишіть її X: ";
        int x;
        cin >> x;
        cout << "Напишіть її Y: ";
        int y;
        cin >> y;
        cout << "Назвіть її: ";
        string name;
        cin >> name;
        Point point = Point(x, y, name);
        for (const Point& p : points){
            if (p == point){
                cout << "Вже є така точка!" << endl;
                system("pause");
                return;
            }          
        }
        points.push_back(point);
        cout << "Точку добавлено!" << endl;
        system("pause");
    }
public:
    void menu(){
        while (true){
            system("cls");
            cout << "1.Добавити точку\n2.Добавити лінію\n3.Добавити фігуру\n4.Вивести щось\n5.Вийти\n";
            char c;
            cin >> c;
            switch (c){
                case '1': addPoint(); break;
                case '2': addLine(); break;
                case '3': addFigura(); break;
                case '4': print(); break;
                case '5': return;
                default: cout << "Введіть число!" << endl; system("pause"); break;
            }
        }
    }
};
enum Unit {
    Centimeter,
    Meter,
    Kilometer,
};

int main(){
    SetConsoleOutputCP(65001);
    Display a;
    a.menu();
}
/*
Зроби фігуру з точок Up Left Center. Порахуй площу і периметр.
https://www.visual-paradigm.com/guide/uml-unified-modeling-language/uml-class-diagram-tutorial/

*/
