/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:10:05 by helin             #+#    #+#             */
/*   Updated: 2025/08/17 17:47:07 by helin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<signal.h>
#include<unistd.h>

volatile sig_atomic_t g_exit_status = 0;

void handle_sigint(int sig)
{
    (void)sig;
    write(1, "\nminishell$ ", 12);    
}
