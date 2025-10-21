/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 17:28:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/21 14:25:58 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"

extern volatile sig_atomic_t g_exit_status;

void setup_signal_wait_heredoc(void)
{
    struct sigaction sa;

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sa.sa_handler = SIG_IGN;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);
}

/** @brief reset the signal inside the process childrend  
*/
void setup_signal_heredoc(void)
{
    struct sigaction sa_sigint;
    struct sigaction sa_sigquit;    

    sigemptyset(&sa_sigint.sa_mask);
    sa_sigint.sa_flags = 0;
    sa_sigint.sa_handler = SIG_DFL;
    sigaction(SIGINT, &sa_sigint, NULL);

    sigemptyset(&sa_sigquit.sa_mask);
    sa_sigquit.sa_flags = 0;
    sa_sigquit.sa_handler = SIG_IGN;
    sigaction(SIGQUIT, &sa_sigquit, NULL);
}
