#include <iostream>
#include <string>
#include <filesystem>
#include <limits>

std::filesystem::path QuickPath(bool wantInput = false){

    bool status = true;
    std::filesystem::path ProductPath; 
    std::string PathStr;

    do{
        if(wantInput){
            if(!status){
                std::cout << "\nfolder not found , please try again :";
            }
            std::cout << "\nplease insert the study path directory: ";
            std::getline(std::cin,PathStr);
            ProductPath = std::filesystem::path(PathStr);
        }else{
            ProductPath = std::filesystem::current_path();
        }

        ProductPath.make_preferred();

        status = std::filesystem::is_directory(ProductPath);
    }while(!status);

    return ProductPath;
}

void CheckFolderPathValidation(std::filesystem::path FolderPath){
    std::cout << FolderPath;
    if(std::filesystem::is_directory(FolderPath)){
        std::cout << "\nfilePath is valid , preparing enviorment";
        FolderPath.append(FolderPath.string().append("\\ContentPool"));
        if(!std::filesystem::is_directory(FolderPath)){
            std::filesystem::create_directory(FolderPath);
        }else{
            std::cout << "\nContentPool already exists, skipping initialization";
        }
    }
}

int main(){

    std::string PathStr;
    char Selection;
    bool ValidateSelect = true;

    do{
        if(!ValidateSelect){
            std::cout << "\ninvalid input , please try again\n";
        }else{
            std::cout << "no study folder was previously applied\nshould we manually add a custom one or dont and use the current path instead? (y/n)\n";
        }
        std::cin >> Selection;
        Selection = (char)std::tolower(Selection);
        ValidateSelect = (Selection == 'y' || Selection == 'n');
    }while(!ValidateSelect);
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');

    auto value = (Selection == 'y' ? QuickPath(true) : QuickPath(false));
    
    CheckFolderPathValidation(value);

    std::cout << "\nplease start adding all the lecture's contents to the ContentPool Folder\nwhen ready, press enter";
    std::string x;
    std::getline(std::cin,x);
    std::string PythonCommand  = "python Classifier.py ";
    PythonCommand.append(value.string());
    PythonCommand.append(R"(\ContentPool)");
    std::cout << PythonCommand;
    std::system(PythonCommand.c_str());

    return 0;
}