/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:11:38 by helin             #+#    #+#             */
/*   Updated: 2025/10/19 18:37:31 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SINGALS_H
# define SINGALS_H

#include <signal.h>
#include <unistd.h>

void    handle_sigint_interactive(int sig);
void    setup_signal_interactive(void);
void    setup_signal_non_interactive(void);
void    setup_signal_child(void);
void    setup_signal_heredoc(void);
void    setup_signal_wait_heredoc(void);
# endif
