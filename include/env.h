/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:22:01 by helin             #+#    #+#             */
/*   Updated: 2025/08/16 13:17:43 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

# include <stddef.h>

typedef struct s_env {
    char            *key;
    char            *value;
    int            exported;
    struct s_env    *next;
} t_env;

t_env   *env_new(char *key, char *value);
t_env   *env_from_envp(char **envp);
int env_add_back(t_env **head, char *key, char *value);
t_env   *env_get(t_env *env_list, const char *key);
int      env_set(t_env **env_list, const char *key, const char *value);
int      env_unset(t_env **env_list, const char *key);
char   **env_to_envp(t_env *env_list);
void     env_clear(t_env **env_list);
void     env_print(t_env *env_list);
void     env_print_sorted(t_env *env_list);
# endif