// Copyright 2024 © Quincy Mattor and Christopher Jimenez. ALL RIGHTS RESERVED

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tester.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmattor <Quincy_Mattor@student.uml.edu>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/08 23:41:36 by qmattor           #+#    #+#             */
/*   Updated: 2024/03/21 12:54:21 by qmattor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#define PATH_TO_TESTS "printer/"

int main() {
  DIR *FD;
  struct dirent *in_file;
  char buffer[BUFSIZ];
  if (NULL == (FD = opendir(PATH_TO_TESTS))) {
    fprintf(stderr, "Error : Failed to open input directory\n");
    return -1;
  }
  int wstatus;
  int total_files;
  int total_right;
  while ((in_file = readdir(FD))) {
    if (!strcmp(in_file->d_name, ".") || !strcmp(in_file->d_name, ".."))
      continue;
    int id = fork();
    if (id == 0) {
      // child
      char *str = ft_strjoin(PATH_TO_TESTS, in_file->d_name);
      int y = open(str, O_RDONLY);
      // not sure why I'm bothering but whatever
      free(str);
      if (y < 0) {
        perror("could not open file\n");
        exit(-1);
      }
      dup2(y, STDIN_FILENO);
      // throw out the literal text, we're not looking at that here
      // and we don't want to muddy up the terminal
      close(STDOUT_FILENO);
      execvp("./parser.out", NULL);
    }
    wait(&wstatus);
    int return_value = WEXITSTATUS(wstatus);
    // this is a bit janky but it works so long as the files are named right

    if (!ft_strncmp("bad", in_file->d_name, 3)) {
      total_right += return_value;
      if (!return_value)
        printf("%s %d\n", in_file->d_name, return_value);
    } else {
      total_right += !return_value;
      if (return_value)
        printf("%s %d\n", in_file->d_name, return_value);
    }
    total_files++;
  }
  printf("total:%i/%i\n", total_right, total_files);
  closedir(FD);
}
