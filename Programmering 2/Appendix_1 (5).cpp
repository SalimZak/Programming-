#include"iostream"
#include"string"
#include"vector"
#include"chrono"
#include"thread"

//oppgave 1
// har m foran medlemsvariablene for å vise at jeg kan implemitere, men mener at det ikke passer noen steder.

class Emne{
  public:
    Emne(std::stirng emnekode, std::string emnenavn, std::shared_ptr<Ansatt> foreleser): m_emnekode{emnekode}, m_emnenavn{emnenavn}, foreleser{foreleser} {};
    friend std::ostream& operator<<(std::ostream& ost, Emne e); //2b
  private:
    std::string m_emnekode;
    std::string m_emnenavn;
    std::shared_ptr<Ansatt> foreleser;
    std::vector<std::shared_ptr<Student>> studenter;
    std::vector<std::shared_ptr<Karakter>> karakterer;
};

class Person{
  public:
      Person(std::string navn, std::string adr, std::string tlf): navn{navn}, adresse{adr}, telefonnummer{tlf} {};
      friend std::ostream& operator<<(std::ostream& ost, Person p);
      virtual void f() = 0;
  private:
    std::string navn;
    std::string adresse;
    std::string telefonnummer;
};

class Student : public Person{
  public:
    Student();
    void () {};
    Student(std::string navn, std::string adr, std::string tlf, std::string studenttid): Person{navn, adr, tlf}, m_studentid{studentid} {}; 
  private:
    std::string m_studentid;
    std::vector<std::shared_ptr<Emne>> emneListe;
};

class Ansatt : public Person{
  public:
    Ansatt(Std::string navn): Person{navn} {};
  private:
    std::string m_stilling;
    bool deltid;
};

class Karakter{
  public:
    Karakter(std::shared_ptr<Student> student, std::shared_ptr<Emne> emne, std::string bokstavKarakter): student{student}, emne{emne}, m_bokstavKarakter{bokstavKarakter} {};
  private:
    std::shared_ptr<Student> student;
    std::shared_ptr<Emne> emne;
    std::string m_bokstavKarakter;
};

class Institutt{
  public:
    Institutt(std::string navn, std::string adr) : navn{navn}, adresse{adr} {};
    void leggTilEmne(std::string emnekode, std::string emnenavn, std::string ansattnavn); //2a
    void skrivUtAlleEmner(); //2b
    bool registrerEmneForStudent(std::string emnekode, std::string studentnavn); //2c
  private:
    std::string navn;
    std::string adresse;
    std::vector<std::shared_ptr<Ansatt>> ansattListe;
    std::vector<std::shared_ptr<Emne>> emneListe;
    std::vector<std::shared_ptr<Student>> studentListe;
};

//overlaste person-klassen

std::ostream& operator<<(std::ostream& ost, Person p){
  return ost << "navn" <<p.navn << "adresse" << p.adresse << "telefonnummer" <<p.telefonnummer << std::endl;
}

// oppgave 2
//a

void Institutt::leggTilEmne(std::string emnekode, std::string emnenavn, std::string ansattnavn){
  emneListe.push_back(std::make_shared<Emne>(emnekode, emnenavn, ansattnavn));
}

//b

void Institutt::skrivUtAlleEmner(){
  for(auto emner : emneListe){
    std::cout << *emner << std::endl;
  }
}

std::ostream& operator<<(std::ostream& ost, Emne e){
  return ost << "emnenavn" <<e.emnenavn << "emnekode" << e.emnekode << std::endl;
}

//c

bool Institutt::registrerEmneForStudent(std::string emnekode, std::string studentnavn) {
  bool detGikk = false;
  for(auto it{studentListe.begin()}; it != studentListe.end(); ++it){
    if(it != detGikk){
      emneListe.push_back(emnekode);
      studenter.push_back(studentnavn);
    }
    return nullptr; //kan gjerne ha false her også, men mener slikt ser best ut.
  }
}

// oppgave 3
//a

class sokeFunksjoner{
  public:
    sokeFunksjoner(std::shared_ptr<Institutt> institutt, int funksjonsvalg, std::string studentnavn, std::string emnekode, std::string bokstavkarakter)
    : institutt{institutt}, funksjonsvalg{-1}, m_studentnavn{studentnavn}, m_emnekode{emnekode}, m_bokstavkarakter{bokstavkarakter} {}; 
    std::shared_ptr<Student> finnStudent(std::string studentnavn); //3b
    void finnAlleStudenterMedKarakter(std::string emnekode, std::string karakter); //3c
    std::shared_ptr<Karakter> sokeFunksjoner::finnEmneKarakter(std::string studentnavn, std::string emnekode); //3d
    std::string get_navn() {return m_studentnavn;} //3b
    std::string get_karakter() {return m_bokstavkarakter;} //3c
    std::string get_emnekode() {return m_emnekode;} //3d
    viritual void f() = 0;
  private:
    std::shared_ptr<Institutt> institutt;
    int funksjonsvalg;
    std::string m_studentnavn;
    std::string m_emnekode;
    std::string m_bokstavkarakter;
};

class StudentAdministrasjonSystem{
  public:
    void static main(std::vector<static_cast<string>> args);
    public static SokeFunksjonVelger(std::shared_ptr<Institutt> institutt, int funksjonsvalg); 
};

//b

std::shared_ptr <Student> sokeFunksjoner::finnStudent(std::string studentnavn){
  for(auto it{studentListe.begin()}; it != studentListe.end(); ++it){
    if(*it.get_navn() == studentnavn){
      return *it;
    }
    return nullptr;
  }
}

//c

void sokeFunksjoner::finnAlleStudenterMedKarakter(std::string emnekode, std::string karakter){
  bool harDenneKarakter = false;
  std::vector<Karakter> karakterliste;
  for(auto kar : karakterer){
    for(auto it = kar.begin(), kar.end(), karakterliste.get_karakter()){
      if(it != karakterliste.end()){
        if(!harDenneKarakter){
          std::cout << "disse har karakteren" << *kar << std::endl; 
        }
      }
    }
  }
} 

//d

class FaantIkkeKarakter : public std::exception{};

std::shared_ptr<Karakter> sokeFunksjoner::finnEmneKarakter(std::string studentnavn, std::string emnekode){
  for(auto it{studentListe.begin()}; it != studentListe.end(); ++it){
    if(*it.get_navn() == studentnavn){
      if(*it.get_emnekode() == emnekode)
        return *it;
        std::cout << "denne eleven fikk" << *it << std::endl;
    }
    FaantIkkeKarakter();
  }
}

//oppgave 4 & 5
void sokerFunksjonVelger(std::vector<Institutt*> vec, int valg);

class IkkeGyldig : public std::exception{};

main int() {
  Institutt institutt;
  
  //thread
  std::vector<Institutt*> vec;
  vec.push_back(&institutt);
  std::thread in_thread(sokerFunksjonVelger, std::ref(vec));
  in_thread.join();
  
  //meny
  std::cout << "Velkommen til hovedmenyen" << std::endl;
  std::cout << "Du kan velge folgende: " << std::endl;
  
  std::cout << "1. skriv ut alle emner " << std::endl;
  std::cout << "2. sok etter en student med navn " << std::endl;
  std::cout << "3. Finn alle studenter i et emne med en karakter (A,B,C,D,E,F) " << std::endl;
  std::cout << "4. Finn karakter til en student i et emne " << std::endl;
  std::cout << "0. for å avslutte " << std::endl;
  
  std::cin >> "valg: " >> valg >> std::endl; 
  
  try{
    while(valg != 0){
      if (valg == 1){
        institutt.skrivUtAlleEmner();
      }
    
      if (valg == 2){
        institutt.finnStudent("studentOne");
      }
    
      if (valg == 3){
        institutt.finnAlleStudenterMedKarakter("Matte", "E");
      }
    
      if (valg == 4){
        institutt.finnEmneKarakter("studentTwelve", "Fysikk");
      }
    }
}
  catch IkkeGyldig(){
    if(valg < 0 || valg > 4){
      std::cout << "Du har tastet feil, velg et tall mellom 0-4" << std::endl;
    }
}
  
  
  
}















