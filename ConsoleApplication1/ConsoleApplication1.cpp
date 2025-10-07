#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

// 152120241050_UðurcanKaya = recursion fonksiyonunu yaptý
// 152120231047_MuhammetKaanKankoç = matrix ve dosya iþlemlerini yaptý
// recursion fonksiyonu ortak çalýþýldý

using namespace std;

const int MAX = 200;  //max row/col 
char matrix[MAX][MAX];  //holds x and " " chars
bool checked[MAX][MAX]; //not to check visited cells again
int rows, cols;

int dr[4] = { -1, 1, 0, 0 };//4 direction moving vectors
int dc[4] = { 0, 0, -1, 1 };

void recursionBlob(int r, int c, int& size, double& sumR, double& sumC) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;//base cases
    if (checked[r][c] || matrix[r][c] != 'x') return;

    checked[r][c] = true;//this cell is now checked cannot be checked again
    size++;//increase pixel count
    sumR += r;//coordinates to calc com.
    sumC += c;

    for (int i = 0; i < 4; i++)//explore recurisvely in 4 direction
        recursionBlob(r + dr[i], c + dc[i], size, sumR, sumC);//calculate neigbors indexes
}

bool loadmatrix(const string& fname) {
    ifstream in(fname);
    if (!in) return false;

    in >> rows >> cols;
    in.ignore();

    for (int i = 0; i < rows; i++) {
        string line;
        getline(in, line);
        for (int j = 0; j < (int)line.size(); j++)
            matrix[i][j] = line[j];
    }

    return true;
}

void printmatrix() {
    cout << "   ";
    for (int j = 0; j < cols; j++) cout << j % 10;
    cout << endl;

    for (int i = 0; i < rows; i++) {
        cout << setw(2) << i % 10 << " ";
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j];
        }
        cout << " " << i % 10 << endl;
    }

    cout << "   ";
    for (int j = 0; j < cols; j++) cout << j % 10;
    cout << endl;
}

void processBlob(int i, int j, int& blobCount) {
    int size = 0;
    double sumR = 0, sumC = 0;
    recursionBlob(i, j, size, sumR, sumC);

    double comR = sumR / size;
    double comC = sumC / size;

    blobCount++;

    cout << "| " << setw(4) << blobCount
        << " | " << setw(10) << size
        << " | " << setw(10) << fixed << setprecision(2) << comR
        << " | " << setw(10) << fixed << setprecision(2) << comC
        << " |\n";
}

void detectBlobsWithTable() {
    int blobCount = 0;

    cout << "\n+------+------------+------------+------------+\n";
    cout << "| BLOB | NoOfPixels | CoM Row    | CoM Column |\n";
    cout << "+------+------------+------------+------------+\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == 'x' && !checked[i][j]) {
                processBlob(i, j, blobCount);
            }
        }
    }

    cout << "+------+------------+------------+------------+\n";
    cout << "\nToplam blob sayisi: " << blobCount << endl;
}

int main() {
    string filename;
    cout << "Dosya adini girin: ";
    cin >> filename;

    if (!loadmatrix(filename)) {
        cerr << "Dosya açilamadi.\n";
        return 1;
    }

    printmatrix();
    detectBlobsWithTable();

    return 0;
}
