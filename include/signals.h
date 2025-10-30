/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:11:38 by helin             #+#    #+#             */
/*   Updated: 2025/10/30 18:15:02 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

# include <signal.h>
# include <unistd.h>

extern volatile sig_atomic_t	g_signal;

void	handle_sigint_interactive(int sig);
void	handle_sigint_non_interactive(int sig);
void	handle_sigquit_non_interactive(int sig);
void	setup_signal_interactive(void);
void	setup_signal_non_interactive(void);
void	setup_signal_child(void);
void	setup_signal_heredoc(void);
void	setup_signal_wait_heredoc(void);

#endif
