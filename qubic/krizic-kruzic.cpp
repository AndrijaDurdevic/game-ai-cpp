
#include "nacin_igre.cpp"

using namespace std;

int main() {

   inicijaliziraj();

   cout<<"Dobrodosli u igricu krizic-kruzic!"<<endl
      <<"Igra se igra u tri dimenzije. ("<<N<<"x"<<N<<"x"<<N<<")"<<endl
      <<"Izaberi jednu od sljedecih opcija:"<<endl
      <<"  1. igraj protiv racunala"<<endl
      <<"  2. promatraj racunalo kako igra protiv sebe"<<endl<<endl;

   int nacin_igre;
   cin >> nacin_igre;
   while (nacin_igre != 1 && nacin_igre != 2 ) {
      cout << "Molim, unesite broj '1' ili '2'!" << endl;
      cin >> nacin_igre;
   }

   if(nacin_igre==1)igracVsKomp();
   if(nacin_igre==2)kompVsKomp();

   return 0;
}
