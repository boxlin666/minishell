/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_signals.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:10:05 by helin             #+#    #+#             */
/*   Updated: 2025/11/01 16:18:22 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"
#include <readline/readline.h>
#include <signal.h>
#include <unistd.h>

/** @brief Handle SIGINT (Ctrl C) in interactive mode.
 * @details This handler is active when the shell is waiting for user input via
 * readline. It prevents the shell from exiting.
 * Furthermore, it cancels the current input line,
 * moves to a new line, and instructs readline to
 * reprint a new prompt.
 * It also sets the global exit status to 130.
 */
void	handle_sigint_interactive(int sig)
{
	(void)sig;
	g_signal = SIGINT;
	write(1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

/** @brief Handles SIGINT (Ctrl+C) in non-interactive mode.
 *  This handler is active when the shell is waiting for child
 * processes to complete. It does nothing visually but
 * only to capture SIGINT and prevent parent shell from terminating.
 */
void	handle_sigint_non_interactive(int sig)
{
	(void)sig;
	g_signal = SIGINT;
}

/** @brief Handles SIGQUIT (Ctrl+ \) in non-interactive mode.
 *  This handler is active when the shell is waiting for child
 * processes to complete. It does nothing but only to prevent
 * parent shell from terminating.
 * */
void	handle_sigquit_non_interactive(int sig)
{
	(void)sig;
	g_signal = SIGQUIT;
}
