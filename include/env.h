/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/10/25 22:07:09 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

# include <stddef.h>

/**
 * @struct s_env
 * @brief the key-value pair of env variable
 */
typedef struct s_env
{
	char			*key;
	char			*value;
	int				exported;
	struct s_env	*next;
}					t_env;

t_env				*env_new(char *key, char *value);
t_env				*env_from_envp(char **envp);
int					env_add_back(t_env **head, char *key, char *value);
t_env				*env_get(t_env *env_list, const char *key);
int					env_set(t_env **env_list, const char *key,
						const char *value);
int					env_unset(t_env **env_list, const char *key);
char				**env_to_envp(t_env *env_list);
void				env_clear(t_env **env_list);
void				env_print(t_env *env_list);
void				env_print_sorted(t_env *env_list);
void				free_env_node(t_env *node);
void				env_remove_key(t_env **head, char *key_to_remove);
void				free_env_list(t_env *env_list);

#endif