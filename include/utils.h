/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 12:07:36 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 18:19:50 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

char	*join_argv(int argc, char **argv);
void	free_split(char **str);
char	*ft_strjoin3(char *s1, char *s2, char *s3);
int		is_valid_identifier(char *key);
int		is_valid_exit_arg(const char *arg, long *value);

#endif