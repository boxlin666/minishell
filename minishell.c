/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 15:27:51 by helin             #+#    #+#             */
/*   Updated: 2025/08/08 15:41:54 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include"minishell.h"
#include"signals.h"
#include"env.h"

int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    signal(SIGINT, handle_sigint);
    // clear_shell();
    shell_loop(envp);
    return (0);
}