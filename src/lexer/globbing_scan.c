/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   globbing_scan.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 18:23:18 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/28 21:07:21 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include <dirent.h>

int	count_nbr_file(t_token *cur_token_struct)
{
	DIR				*dir;
	struct dirent	*entry;
	int				nbr_file;

	nbr_file = 0;
	dir = opendir(".");
	if (!dir)
		return (-1);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] == '.' && cur_token_struct->result[0] != '.')
		{
			entry = readdir(dir);
			continue ;
		}
		if (ft_fnmatch(cur_token_struct->result, entry->d_name))
			nbr_file++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (nbr_file);
}

void	init_glob_struct(t_token *cur_token_struct, t_glob *glob, bool *status)
{
	glob->nbr_file = count_nbr_file(cur_token_struct);
	if (glob->nbr_file < 0)
	{
		*status = false;
		return ;
	}
	glob->dir = opendir(".");
	if (!glob->dir)
	{
		*status = false;
		return ;
	}	
	glob->result = malloc(sizeof(char *) * (glob->nbr_file + 1));
	if (!glob->result)
	{
		if (glob->dir)
			closedir(glob->dir);
		*status = false;
		return ;
	}
	glob->entry = readdir(glob->dir);
	*status = true;
}

char	**fill_array_result(t_token *cur_token_struct, t_glob *glob,
		bool *status)
{
	int		i;	

	i = 0;
	while (glob->entry != NULL)
	{
		if (glob->entry->d_name[0] == '.' && cur_token_struct->result[0] != '.')
		{	
			glob->entry = readdir(glob->dir);
			continue ;
		}
		if (ft_fnmatch(cur_token_struct->wildcard, glob->entry->d_name))
		{
			glob->result[i] = ft_strdup(glob->entry->d_name);
			if (!glob->result[i])
				return (*status = false, free_partial_result(glob->result, i),
					NULL);
			i++;
		}
		glob->entry = readdir(glob->dir);
	}
	glob->result[i] = NULL;
	*status = true;
	return (glob->result);
}

char	**read_files_to_array(t_token *cur_token_struct, bool *status)
{
	t_glob	glob;

	init_glob_struct(cur_token_struct, &glob, status);
	if (*status == false)
		return (NULL);
	glob.result = fill_array_result(cur_token_struct, &glob, status);
	if (*status == false)
	{
		if (glob.dir)
			closedir(glob.dir);
		return (NULL);
	}
	closedir(glob.dir);
	sort_result(glob.result);
	*status = true;
	return (glob.result);
}
