/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helin <helin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 10:11:38 by helin             #+#    #+#             */
/*   Updated: 2025/09/29 12:33:00 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SINGALS_H
# define SINGALS_H

#include <signal.h>

void	handle_sigint(int sig);
void	setup_sigaction_struct();

# endif
