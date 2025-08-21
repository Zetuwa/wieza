#include <iostream>
#include "h/staty.h"
#include "h/colors.h"
#include "h/dialogue.h"
#include "h/global.h"

int w()
{
    std::cout << "\x1b[5m\n\nWcisnij ENTER, zeby przejsc dalej\n\n" << RESET;
    std::cin.get();
    system("cls");
    return 0;
}

int intro()
{
    system("cls");
    std::cout << "Dawno, dawno temu...";
    w();
    std::cout << "Calkiem niedaleko stad...";
    w();
    std::cout << "Stala" << RED << " wieza" << RESET << ".";
    w();
    std::cout << "Zbudowana przez starozytne bostwo.";
    w();
    std::cout << "Nie... Nie bostwo...";
    w();
    std::cout << "Wieza urosla z ziemi nie za moca boga.";
    w();
    std::cout << "Za pomoca sily. Energii. Za moca swoja wlasna. Tylko i wylacznie.";
    w();
    std::cout << "A na jej szczycie skryty skarb.";
    w();
    std::cout << "Taki, ktoremu nikt nie moze sie oprzec.";
    w();
    std::cout << "Z calego swiata podroznicy przybywaja tu, by go zdobyc.";
    w();
    std::cout << "Dzis kolejna osoba staje w jej cieniu.\n\n";
    return 0;
}

void name(staty& player)
{
    std::cout << "Jak ma na imie?\n\n";
    std::string name;

    std::getline(std::cin >> std::ws, name);
    name[0] = std::toupper(name[0]);
    player.set_name(name);

    system("cls");
    std::cout << "Jakie sa jej barwy?\n\n";
    std::cout << "\x1b[38;5;45m 1." << player.get_name() << "\n";
    std::cout << "\x1b[38;5;199m 2." << player.get_name() << "\n";
    std::cout << "\x1b[38;5;171m 3." << player.get_name() << "\n";
    std::cout << "\x1b[38;5;209m 4." << player.get_name() << "\n";
    std::cout << "\x1b[38;5;148m 5." << player.get_name() << RESET << "\n";

    std::string name_color = "";
    std::string full_name = "";

    int x = 0;
    int w = walidacja(x);
    switch (w)
    {
    case 1:
    {
        name_color = "\x1b[38;5;45m";
        break;
    }
    case 2:
    {
        name_color = "\x1b[38;5;199m";
        break;
    }
    case 3:
    {
        name_color = "\x1b[38;5;171m";
        break;
    }
    case 4:
    {
        name_color = "\x1b[38;5;209m";
        break;
    }
    case 5:
    {
        name_color = "\x1b[38;5;148m";
        break;
    }
    default:
    {
        std::cout << "Nieprawidlowa opcja!\n";
    }
    }
	if (w < 1 || w > 5) { name_color = "\x1b[38;5;45m"; }
    full_name = name_color + player.get_name() + RESET;
    player.set_name(full_name);
    PLAYERNAME = name_color;

    system("cls");
    std::cout << player.get_name() << " nie przybywa samotnie.\n\nMa ze soba towarzysza, kupca, imieniem...\n\n";
    std::getline(std::cin >> std::ws, name);
    name[0] = std::toupper(name[0]);
    name_color = "\x1b[38;5;99m";
    full_name = name_color + name + RESET;
    SK_NAME = full_name;

    system("cls");
}


int event5_warning(staty& player)
{
    std::cout << "\n\nGdy " << player.get_name() << " wraca z polowania, " << SK_NAME << " wychodzi mu na przeciw.";
    w();
    std::cout << SK_NAME << "? Co ty tu robisz? - Pyta " << player.get_name();
    w();
    std::cout << "Ah, " << PLAYERNAME << dial_shopkeep_petname[losowanie(0, dial_shopkeep_petname.size() - 1)] << RESET << ", w koncu jestes. - Odrzeka " << SK_NAME;
    w();
    std::cout << "Przybywam cie ostrzec, " << PLAYERNAME << dial_shopkeep_petname[losowanie(0, dial_shopkeep_petname.size() - 1)] << RESET << ". Niepokojace odglosy dobiegaja z pietra wyzej. - Wyjasnia " << SK_NAME;
    w();
    std::cout << "Radzilbym nam, bysmy dobrze sie przygotowali \nprzed wkroczeniem na nie, " << PLAYERNAME << dial_shopkeep_petname[losowanie(0, dial_shopkeep_petname.size() - 1)] << RESET << ". - Ostrzega " << SK_NAME << " i oddala sie w strone sklepu.\n\n";
    return 0;
}

int event5(staty& player)
{
    item equipped_sword = player_eq[1];
    item equipped_shield = player_eq[2];

    player.set_hp(player.get_max_hp());
    std::cout << player.get_name() << " wspina sie na 5 pietro - wielka, piekna sale biesiadna.\n\nSciany z marmuru blyszcza sie w blasku kandelabr.\n\nA jednak, na wielkim, okraglym stole, ostal sie tylko kurz.";
    w();
    std::cout << player.get_name() << ": Cos tu jest nie tak...";
    w();
    std::cout << player.get_name() << ": Cisza...";
    w();
    std::cout << player.get_name() << ": " << SK_NAME << "? To ty? Halo!\n\nSzum rozbrzmiewa w oddali.";
    w();
    std::cout << player.get_name() << ": Halo!!!\n\n''Halo!!!'' - powtarza Echo.\n\n";
    std::cout << "Co teraz?\n\n1. Pojdz w strone Echa\n2. Oddal sie od Echa\n\n";
    int x = 0;
    int branch = walidacja(x);
    switch (branch)
    {
    case 1:
    {
        system("cls");
        std::cout << player.get_name() << ": Hej! Pokaz sie!\n\n''Hej! Pokaz sie!'' - powtarza Echo.";
        w();
        std::cout << player.get_name() << " zbliza sie do olbrzymiej kotary, zza ktorej dochodzi szum.";
        if (player_eq[1].get_stat_total() > 0) 
        {
            std::cout << "\n\nW reku dzierzy swoj orez, " << equipped_sword.get_name() << ", mierzac nim w strone kurtyny.";
        }
        w();
        std::cout << "Nagle... Ruch zza kotary!";
        w();
        if (player_eq[1].get_stat_total() > 0)
        {
            std::cout << "Bez chwili namyslu " << player.get_name() << " rusza na przod, dzgajac figure.";
            w();
            std::cout << "W tej samej chwili "<< player.get_name() <<" czuje bol w okolicy podbrzusza.";
            w();
            std::cout << player.get_name() << ": Argh!!!\n\n" << MAGENTA << "Echo: Argh!!!" << RESET;
        }
        else if (player_eq[2].get_stat_total() > 0)
        {
            std::cout << "W ostatniej chwili " << player.get_name() << " zaslania sie przed atakiem, a " << equipped_shield.get_name() << " blokuje obrazenia.";
            w();
        }
        else
        {
            std::cout << "Nim " << player.get_name() << " ma czas zareagowac, postac rusza przed siebie w ataku.";
            w();
            std::cout << player.get_name() << " wydaje z siebie skowyt, czujac na twarzy pelna sile uderzenia.";
            w();
            std::cout << player.get_name() << ": Argh!!!\n\n" << MAGENTA << "Echo: Argh!!!" << RESET;

        }
        w();
        std::cout << player.get_name() << ": Czym ty, u diabla, jestes?!\n\n" << MAGENTA << "Echo: Czym ty, u diabla, jestes?!" << RESET;
        w();
        std::cout << player.get_name() << ": No bez jaj...\n\n" << MAGENTA << "Echo: No, bez!\n\n" << RESET;
        return 1;
        break;
    }
    case 2:
    {
        std::cout << player.get_name() << " odwraca sie i zaczyna maszerowac w przeciwna strone, gdy nagle...";
        w();
        std::cout << "Lup!";
        w();
        std::cout << player.get_name() << " pada na ziemie, czujac potezny cios na czasce.";
        w();
        std::cout << player.get_name() << ": Argh!!!\n\n" << MAGENTA << "Echo: Argh!!!" << RESET;
        w();
        std::cout << player.get_name() << ": Czym ty, u diabla, jestes?!\n\n" << MAGENTA << "Echo: Czym ty, u diabla, jestes?!" << RESET;
        w();
        std::cout << player.get_name() << ": No bez jaj...\n\n" << MAGENTA << "Echo: No, bez!\n\n" << RESET;
        return 0;
        break;
    }
    default :
    {
        std::cout << "Jedno z dwoch.";
        break;
    }
    }
}

int event10_warning(staty& player)
{
    std::cout << player.get_name() << " pnie sie w gore schodow.\n\nTak wiele bitew, tak wiele przelanej krwi pozniej...";
    w();
    std::cout << "W koncu, nareszcie, na szczycie.";
    w();
    std::cout << "Zadnych zlotych porad tym razem, " << SK_NAME << "? - pyta " << player.get_name();
    w();
    std::cout << "A co tu duzo gadac, " << PLAYERNAME << dial_shopkeep_petname[losowanie(0, dial_shopkeep_petname.size() - 1)] << RESET << "? - odpowiada pytaniem " << SK_NAME;
    w();
    std::cout << "Jak wejdziemy w koncu na gore, wtedy moge nam gratulowac, " << PLAYERNAME << dial_shopkeep_petname[losowanie(0, dial_shopkeep_petname.size() - 1)] << RESET << ".";
    w();
    std::cout << "Jestesmy gotowi na ostatni krok, " << SK_NAME << "? - upewnia sie " << player.get_name();
    w();
    std::cout << "Jestesmy, " << player.get_name() << ". Przygotuj sie dobrze i chodzmy. - Usmiecha sie " << SK_NAME << "\n\n";
    return 0;

}

int event10(staty& player)
{
    std::cout << player.get_name() << " i " << SK_NAME << " nareszcie wkraczaja na pietro 10.";
    w();
    std::cout << "Ogromne, drewniane drzwi otwieraja sie przed nimi, necac ich, by wkroczyli do srodka.";
    w();
    std::cout << "Wkraczaja do ogromnego pomieszczenia, a ich oczom ukazuje sie...";
    w();
    std::cout << "Pustka.";
    w();
    std::cout << "Dwojka rozglada sie dookola w poszukiwaniu ukrytych skarbow.";
    w();
    std::cout << "Nic. Nic. Nic.";
    w();
    std::cout << "To wszystko znaczylo nic.";
    w();
    std::cout << "Nigdy nie bylo zadnego skarbu. - Szepcze cicho " << SK_NAME;
    w();
    std::cout << "Nie mow tak! Na pewno cos tutaj jest... Musi byc! - Odkrzykuje " << player.get_name();
    w();
    std::cout << SK_NAME << " siada na ziemi i spuszcza glowe.";
    w();
    std::cout << "Prosze, " << SK_NAME << ", pomoz mi szukac! - Blaga " << player.get_name();
    w();
    std::cout << "Cichy smiech rozbrzmiewa po pustych scianach.";
    w();
    std::cout << "Nic nie rozumiesz, co? - Pociaga nosem " << SK_NAME;
    w();
    std::cout << "Jestesmy tutaj jedyna para odkrywcow. Jedynymi, ktorzy dotarli na sama gore.";
    w();
    std::cout << "I? - pyta " << player.get_name();
    w();
    std::cout << "Moze byc tylko jedno. - Podnosi glowe " << SK_NAME;
    w();
    std::cout << player.get_name() << " prycha w niedowierzaniu.";
    w();
    std::cout << "Chyba zartujesz. - Zalamuje rece " << player.get_name();
    w();
    std::cout << SK_NAME << " podnosi sie powoli, obnazajac bron.";
    w();
    std::cout << "Hej, " << SK_NAME << ", co ty robisz? - " << player.get_name() << " unosi rece uspokajajaco.";
    w();
    std::cout << "To, co musze, " << player.get_name() << ". - Szepcze " << SK_NAME << ", jego oczy pozbawione blasku.\n\n";
    return 0;
}


int end(staty& player)
{
    std::cout << player.get_name() << " patrzy ze smutkiem, jak bezsilne cialo opada na ziemie w kaluzy krwi.";
    w();
    std::cout << SK_NAME << " upada. Ironicznie, w ostatnich chwilach, w pozbawione blasku oczy na nowo wstepuje koloryt.";
    w();
    std::cout << player.get_name() << " kleka nad cialem przyjaciela, lapiac w dlonie ow blednaca twarz.";
    w();
    std::cout << "Czemu? Czemu?! - wykrzykuje " << player.get_name() << " prosto w gasnaca par oczu. " << SK_NAME << " nie odpowiada.";
    w();
    std::cout << "Po tak dlugim czasie, nareszcie objawil sie prawdziwy skarb przekletej " << RED << "wiezy" << RESET << ".";
    w();
    std::cout << "Bol. Cierpienie. Niemozliwe do objecia sercem cierpienie i zal.";
    w();
    std::cout << "Zatracenie.";
    w();
    std::cout << "Bialy blask rozlal sie po pomieszczeniu, odbierajac kolor wszystkiemu na swej drodze.";
    w();
    std::cout << "''Czego pragniesz?''";
    w();
    std::cout << "Padlo niewypowiedziane pytanie, nie glosem, a uczuciem.";
    w();
    std::cout << "Zycia. - Szepcze " << player.get_name() << ".";
    w();
    std::cout << "''Co za nie oddasz?''";
    w();
    std::cout << "Wszystko.";
    w();
    std::cout << "Tchnienie.";
    w();
    std::cout << "Blask zanika, ustepujac ciemnosci.";
    w();
    std::cout << player.get_name() << " czuje drganie pod zmeczonymi palcami. To " << SK_NAME << "!";
    w();
    std::cout << "Co sie... stalo? - Pyta z chrypa w glosie " << SK_NAME;
    w();
    std::cout << "Ogromna para drzwi otworzyla sie przed nimi raz jeszcze.";
    w();
    std::cout << "Przed ich oczami pojawily sie schody, prowadzace do gory.";
    w();
    std::cout << "Nic, " << SK_NAME << ". - Odpowiada cicho " << player.get_name();
    w();
    std::cout << "Wstawaj, przed nami dluga droga. - Mowi " << player.get_name() << " klepiac przyjaciela po policzku.";
    w();
    std::cout << RED << "Koniec." << RESET;
    w();
    std::cout << "Mozesz teraz podrozowac do gory bez konca. Powodzenia!\n\n\n\n\n";
    return 0;
}