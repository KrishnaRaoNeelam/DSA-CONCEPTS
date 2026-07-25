#include<iostream>
using namespace std;

class palindromechecker
{
    private:
    int number;
    public:
    palindromechecker(int num)
    {
        number=num;
    }
    bool ispalindrome()
    {
        int originalnum=number;
        int reversednum=0;
        int remainder;

        while(number!=0)
        {
             remainder=number%10;
             reversednum=reversednum*10+remainder;
             number=number/10;
        }
        return originalnum==reversednum;

    }
};


int main()
{
int n;
cout<<"enter the value of n:"<<endl;
cin>>n;
palindromechecker checker(n);
if(checker.ispalindrome())
{
    cout<<"entered number is palindrome.."<<n<<endl;
}
else{
    cout<<"entered number is not palindrome.."<<n<<endl;
}

    return 0;
}
    