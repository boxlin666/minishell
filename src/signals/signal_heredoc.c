/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanzhao <yanzhao@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 17:28:12 by yanzhao           #+#    #+#             */
/*   Updated: 2025/10/19 18:38:30 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"

extern volatile sig_atomic_t g_exit_status;

/*void handle_sigint_heredoc(int sig)
{
    (void)sig;
    write(1, "\n", 1);
}

void handle_sigquit_heredoc(int sig)
{
    (void)sig;
}*/

void setup_signal_wait_heredoc(void)
{
    struct sigaction sa;

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; // 可以考虑添加 SA_RESTART

    // 设置为 SIG_IGN (忽略)
    sa.sa_handler = SIG_IGN;

    // 应用到 SIGINT 和 SIGQUIT
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);
}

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