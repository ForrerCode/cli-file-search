/* findfile.cc

Created by: A. Forrer

Date: 5/15/25

This program searches through a specified directory for files whose names either
contain or match the target string given. If no directory is entered through the
command line then the current working directory is searched. The program may 
also search each directory that matches or contains the target string. 
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>

int checkSwitches(int, char**, bool*, bool*);
DIR* openDirectory(char*);
void searchDir(DIR*, char*, bool, bool, char*);

int main(int argc, char *argv[])
{
	bool recurSearch = false, exactSearch = false; 
	int switchNum;
	char *target, directory[128];
	DIR *targetDir;
	
	 //checks for a valid number of arguments from the command line
	if(argc < 2 || argc > 5)
	{
		fprintf(stderr, "error: invalid number of arguments.\n");
		fprintf(stderr, "usage: findfile [-r] [-x] target [directory]\n");
		exit(1);
		
	}
	
	switchNum = checkSwitches(argc, argv, &recurSearch, &exactSearch);
	
	 //sets the target from the command line argument
	target = argv[switchNum + 1];
	
	if(argc == switchNum + 3)
	{
		 //opens the directory given in the command line argument
		strcpy(directory, argv[switchNum + 2]);
		targetDir = openDirectory(directory);
	}
	else if (argc > switchNum + 3)
	{
		fprintf(stderr, "Error: Only one directory can be provided.\n");
		fprintf(stderr, "usage: findfile [-r] [-x] target [directory]\n");
		exit(1);
	}
	else
	{
		 //sets directory as current working directory
		strcpy(directory, ".");
		targetDir = openDirectory(directory);
	}
	
	searchDir(targetDir, target, recurSearch, exactSearch, directory);
	closedir(targetDir);
}


 //checks which and how many switches were passed from the command line. returns
 //the number of switches entered.
int checkSwitches(int numArgs, char **arguments, bool *rSearch, bool *xSearch)
{
	int switchNum = 0; 
	
	for(int i = 0; i < numArgs; i++)
	{
		if(strcmp(arguments[i], "-r") == 0 && i == 1)
		{
			*rSearch = true;
			switchNum++;
		}
		else if(strcmp(arguments[i], "-x") == 0 && (i == 1 || i == 2))
		{
			*xSearch = true;
			switchNum++;
		}
		else if(strlen(arguments[i]) == 2 && strchr(arguments[i], '-'))
		{
			fprintf(stderr, "Error: invalid switch %s.\n", arguments[i]);
			fprintf(stderr, "usage: findfile [-r] [-x] target [directory]\n");
			exit(1);
		}
	}
	
	return switchNum;
}

 //opens the directory from the given char pointer and checks for errros
DIR* openDirectory(char* dirName)
{
	DIR* dir = opendir(dirName);
	if(dir == NULL)
	{
		if(errno == EACCES)
		{
			fprintf(stderr, "Error: can not open directory %s:", dirName);
			fprintf(stderr, " Permission denied\n");
			exit(1);
		}
		else if(errno == ENOENT)
		{
			fprintf(stderr, "Error: can not open directory %s:", dirName);
			fprintf(stderr, " No such directory\n");
			exit(1);
		}
		else if(errno == ENOTDIR)
		{
			fprintf(stderr, "Error: can not open directory %s:", dirName);
			fprintf(stderr, " Not a directory\n");
			exit(1);
		}
		else
		{
			fprintf(stderr, "Error: can not open directory %s", dirName);
			exit(1);
		}
	}
	return dir;
}


 //searches through the given directory for files which contain the target
 //string. If rSearch is true it searches each directory recursively. If xSearch
 //is true it looks for files which match the target string exactly.
void searchDir(DIR *dir, char *target, bool rSearch, bool xSearch, 
			   char *dirPath)
{
	struct dirent *entry;
	entry = readdir(dir);
	while(entry != NULL)
	{
		if(strcmp(entry->d_name, "..") == 0 || strcmp(entry->d_name, ".") == 0)
		{
		}
		else
		{
			//Searches for the exact match to the target
			if(xSearch)
			{
				if(strcmp(entry->d_name, target) == 0)
				{
					if(entry->d_type == DT_DIR)
					{
						fprintf(stdout, "%s/%s/\n", dirPath, entry->d_name);
					}
					else
						fprintf(stdout, "%s/%s\n", dirPath, entry->d_name);
				}
			}
			 //Searches for target in the name of the file
			else
			{
				if(strstr(entry->d_name, target) != 0)
				{
					if(entry->d_type == DT_DIR)
					{
						fprintf(stdout, "%s/%s/\n", dirPath, entry->d_name);
					}
					else
						fprintf(stdout, "%s/%s\n", dirPath, entry->d_name);
				}
			}
			
			//Recursively searches the directories for the target
			if(rSearch && entry->d_type == DT_DIR)
			{
				char temp2[128];
				strcpy(temp2, dirPath);
				strcat(temp2, "/");
				strcat(temp2, entry->d_name);
				DIR *newDir = openDirectory(temp2);
				if(newDir != NULL)
				{
					searchDir(newDir, target, rSearch, xSearch, temp2);
				}
			}
		}
		entry = readdir(dir);
	}
}