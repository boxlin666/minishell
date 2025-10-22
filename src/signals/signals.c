/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:10:05 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 18:44:50 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <signal.h>
#include <unistd.h>
#include "signals.h"

volatile sig_atomic_t g_signal = 0;
volatile sig_atomic_t g_exit_status = 0;

/** @brief Handle SIGINT (Ctrl C) in interactive mode.
* @details This handler is active when the shell is waiting for user input via
* readline. It prevents the shell from exiting.
* Furthermore, it cancels the current input line,
* moves to a new line, and instructs readline to
* reprint a new prompt.
* It also sets the global exit status to 130.
*/
void handle_sigint_interactive(int sig)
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
void handle_sigint_non_interactive(int sig)
{
    (void)sig;
	g_signal =SIGINT;
}
/** @brief Handles SIGQUIT (Ctrl+ \) in non-interactive mode.
 *  This handler is active when the shell is waiting for child
 * processes to complete. It does nothing but only to prevent
 * parent shell from terminating.
 * */
void handle_sigquit_non_interactive(int sig)
{
    (void)sig;
	g_signal = SIGQUIT;
}

/**
 * @brief Configures signal handlers for non-interactive mode.
 * @details This function should be called before the shell waits for child
 * processes (ex: before calling waitpid). It sets SIGINT and SIGQUIT to
 * be caught by empty handlers.
 */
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

/**
 * @brief Configures signal handlers for interactive mode.
 * @details This function should be called when the shell is about to wait
 * for user input via readline. It sets SIGINT to refresh a new prompt and
 * sets SIGQUIT to be ignored (SIG_IGN).
 */
void    setup_signal_interactive(void)
{
	struct  sigaction sa;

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
void    setup_signal_child(void)
{
	struct  sigaction sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_DFL;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}
