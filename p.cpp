//function with parameters and with a return value..
#include<iostream>
using namespace std;

class camera
{
    public:
    void takephoto()
    {
        cout<<"Taking a photo.."<<endl;
    }
};
class musicplayer
{
    public:
    void playmusic()
    {
        cout<<"playing a music.."<<endl;
    }
};
class smartphone:public camera, public musicplayer
{
    public:
    void makecall()
    {
        cout<<"making a phone call.."<<endl;
    }
};

int main()
{
    smartphone s1;
    s1.takephoto();
    s1.playmusic();
    s1.makecall();

    return 0;
}