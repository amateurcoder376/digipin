#include "digipin.h"
// Implement your code here

using namespace std;

// SOME HELPER FUNCTIONS DECLATIONS, WHICH MAY HELP YOU IMPLEMENT THE TASK

// Digipin symbols grid
array<array<char, 4>, 4> GRID = {{{'F', 'C', '9', '8'},
                                  {'J', '3', '2', '7'},
                                  {'K', '4', '5', '6'},
                                  {'L', 'M', 'P', 'T'}}};

// function to get the grid index corresponding to a Digipin symbols
pair<int, int> symbolToRC(char s)
{
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            if (GRID[r][c] == s)
                return {r, c};
    return {0, 0};
}

pair<int, int> symRC(char s)
{
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            if (GRID[r][c] == s)
                return {r, c};
    return {-1, -1};
}

void applyGridlineRules(double &lat, double &lon,
                        double latMin, double latMax,
                        double lonMin, double lonMax)
{
    // To handle coordinates coinciding with DIGIPIN Grid Lines
    // shift by 1e-12 in the correct direction according to the specification;
    if(lat==latMax) lat-=1e-12;
    if(lon==lonMax) lon-=1e-12;
}

// TASK IS TO IMPLEMENT THE FOLLOWING TWO FUNCTIONS

string Digipin::encode(double lat, double lon)
{
    // Implement to get Digipin from latitude and longitude values
    double latMin=2.5,latMax=38.5,lonMin=63.5,lonMax=99.5;
    double x=36,y=36;
    string ans="";
    for(int i=0;i<10;i++){
        x=x/4,y=y/4;
        int xind,yind;
        applyGridlineRules(lat,lon,latMin,latMax,lonMin,lonMax);
        if(lon>=lonMin && lon<lonMin+x){
            lonMax=lonMin+x;
            xind=0;
        }else if(lon>=lonMin+x && lon<lonMin+2*x){
            lonMin=lonMin+x;
            lonMax=lonMin+2*x;
            xind=1;
        }else if(lon>=lonMin+2*x && lon<lonMin+3*x){
            lonMax=lonMin+3*x;
            lonMin=lonMin+2*x;
            xind=2;
        }else if(lon>=lonMin+3*x && lon<=lonMin+4*x){
            lonMin=lonMin+3*x;
            xind=3;
        }else{
            return "-1";
        }
        if(lat>=latMin && lat<latMin+y){
            latMax=latMin+y;
            yind=3;
        }else if(lat>=latMin+y && lat<latMin+2*y){
            latMin=latMin+y;
            latMax=latMin+2*y;
            yind=2;
        }else if(lat>=latMin+2*y && lat<latMin+3*y){
            latMax=latMin+3*y;
            latMin=latMin+2*y;
            yind=1;
        }else if(lat>=latMin+3*y && lat<=latMin+4*y){
            latMin=latMin+3*y;
            yind=0;
        }else{
            return "-1";
        }
        ans+=GRID[yind][xind];
    }
  return ans;
}

pair<double, double> Digipin::decode(string &code)
{
    // Implement to get the center of the bounding box
    if(code.size()!=10)return {-1,-1};
    int xbound=0,ybound=0;
    double latMin=2.5,latMax=38.5,lonMin=63.5,lonMax=99.5;
    double x=36,y=36;
    for(int i=0;i<10;i++){
        x=x/4,y=y/4;
        ybound=symRC(code[i]).first;
        xbound=symRC(code[i]).second;
        if(xbound==-1 || ybound==-1) return {-1,-1};
        else{
            lonMin+=xbound*x;
            lonMax=lonMin+x;
            latMax-=ybound*y;
            latMin=latMax-y;
        }
    }
    double lat=(latMin+latMax)/2,lon=(lonMin+lonMax)/2;
    return {lat, lon};

  // Return center of the cell
}
