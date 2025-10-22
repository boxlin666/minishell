/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:11:38 by helin             #+#    #+#             */
/*   Updated: 2025/10/22 14:28:38 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SINGALS_H
# define SINGALS_H

#include <signal.h>
#include <unistd.h>

extern volatile sig_atomic_t g_signal;

void    handle_sigint_interactive(int sig);
void    setup_signal_interactive(void);
void    setup_signal_non_interactive(void);
void    setup_signal_child(void);
void    setup_signal_heredoc(void);
void    setup_signal_wait_heredoc(void);
# endif
