/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:10:05 by helin             #+#    #+#             */
/*   Updated: 2025/10/13 21:15:54 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t g_exit_status = 0;

void handle_sigint_interactive(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void handle_sigint_non_interactive(int sig)
{
    (void)sig;
    g_exit_status = 130; 
    write(1, "\n", 1);
}

void handle_sigquit_non_interactive(int sig)
{
    (void)sig;
    g_exit_status = 131;
	write(1, "\n", 1);
}

void setup_signal_non_interactive(void) 
{
    struct sigaction sa;

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; 
    sa.sa_handler = handle_sigint_non_interactive;
    sigaction(SIGINT, &sa, NULL);
    sa.sa_handler = handle_sigquit_non_interactive;
    sigaction(SIGQUIT, &sa, NULL);
}

void handle_sigquit_interactive(int sig)
{
	(void)sig;
	write(1, "\n", 1);
}

void    setup_signal_interactive(void) 
{
	struct  sigaction sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = handle_sigint_interactive;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = handle_sigquit_interactive;
	sigaction(SIGQUIT, &sa, NULL);
}

void    setup_signal_child(void) 
{
	struct  sigaction sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}
