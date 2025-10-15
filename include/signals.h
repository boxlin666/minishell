/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:11:38 by helin             #+#    #+#             */
/*   Updated: 2025/10/13 20:41:36 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SINGALS_H
# define SINGALS_H

#include <signal.h>

void    handle_sigint_interactive(int sig);
void    setup_signal_interactive(void);
void    setup_signal_non_interactive(void);
void    setup_signal_child(void);

# endif
