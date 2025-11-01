/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 17:28:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/11/01 18:11:57 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"
#include <readline/readline.h>
#include <unistd.h>

void	handle_sigint_wait_heredoc(int sig)
{
	if(sig == SIGINT)
	{
		g_signal = SIGINT;
		write(1, "\n", 1);
	}
}

void	setup_signal_wait_heredoc(void)
{
	struct sigaction	sa_sigint;
	struct sigaction	sa_sigquit;	
	
	sigemptyset(&sa_sigint.sa_mask);
	sa_sigint.sa_flags = 0;
	sa_sigint.sa_handler = handle_sigint_wait_heredoc;
	sigaction(SIGINT, &sa_sigint, NULL);

	sigemptyset(&sa_sigquit.sa_mask);
	sa_sigquit.sa_flags = 0;
	sa_sigquit.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa_sigquit, NULL);
}

void	handle_signal_heredoc(int sig)
{
	if (sig == SIGINT)
	{
		g_signal= SIGINT;
	}
}

/** @brief reset the signal inside the process child
 */
void	setup_signal_heredoc(void)
{
	struct sigaction	sa_sigint;
	struct sigaction	sa_sigquit;

	sigemptyset(&sa_sigint.sa_mask);
	sa_sigint.sa_flags = 0;
	sa_sigint.sa_handler = handle_signal_heredoc;
	sigaction(SIGINT, &sa_sigint, NULL);
	sigemptyset(&sa_sigquit.sa_mask);
	sa_sigquit.sa_flags = 0;
	sa_sigquit.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa_sigquit, NULL);
}
