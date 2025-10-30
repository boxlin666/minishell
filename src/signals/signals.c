/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:10:05 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 17:51:36 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"
#include <readline/readline.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t	g_signal = 0;

/**
 * @brief Configures signal handlers for non-interactive mode.
 * @details This function should be called before the shell waits for child
 * processes (ex: before calling waitpid). It sets SIGINT and SIGQUIT to
 * be caught by empty handlers.
 */
void	setup_signal_non_interactive(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handle_sigint_non_interactive;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = handle_sigquit_non_interactive;
	sigaction(SIGQUIT, &sa, NULL);
}

/**
 * @brief Configures signal handlers for interactive mode.
 * @details This function should be called when the shell is about to wait
 * for user input via readline. It sets SIGINT to refresh a new prompt and
 * sets SIGQUIT to be ignored (SIG_IGN).
 */
void	setup_signal_interactive(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handle_sigint_interactive;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa, NULL);
}

/** @brief once we enter into the children process, we need to
 * redefine the SIGINT SIGQUIT, so the children process could
 * be interrupted or quit sucessfully by hitting Ctrl+C / Ctrl +/
 */
void	setup_signal_child(void)
{
	struct sigaction	sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}
