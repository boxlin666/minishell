#include "minishell.h"
#include "parser.h"
#include "libft.h"
#include "xwarp.h"

char	**create_argv(const char **args)
{
	int	count = 0;
	while (args[count])
		count++;
	char **argv = (char **)malloc(sizeof(char *) * (count + 1));
	for (int i = 0; i < count; i++)
		argv[i] = xstrdup(args[i]);
	argv[count] = NULL;
	return (argv);
}

// Factory function to create a new t_redir node
t_redir	*new_redir_node(const char *target, t_redir_type type)
{
	t_redir *node = (t_redir *)malloc(sizeof(t_redir));
	node->target = xstrdup(target);
	node->type = type;
	node->heredoc_fd = -1;
	node->to_expand = true;
	node->next = NULL;
	return (node);
}

// Factory function to create a new t_cmd node
t_cmd	*new_cmd_node(const char **args, bool is_builtin, const char *path)
{
	t_cmd *node = (t_cmd *)malloc(sizeof(t_cmd));
	node->argv = create_argv(args);
	node->path = path ? strdup(path) : NULL;
	node->pid = -1; // Default PID
	node->infile = STDIN_FILENO;
	node->outfile = STDOUT_FILENO;
	node->setup_error = 0;
	node->is_builtin = is_builtin;
	node->redirs = NULL;
	node->next = NULL;
	return (node);
}

// Utility to add a redirection to a command
void	add_redir_to_cmd(t_cmd *cmd, t_redir *redir)
{
	if (!cmd->redirs)
		cmd->redirs = redir;
	else
	{
		t_redir *current = cmd->redirs;
		while (current->next)
			current = current->next;
		current->next = redir;
	}
}

t_cmd	*mock_parser(const char *test_case)
{
	t_cmd *head = NULL;

	if (ft_strcmp(test_case, "ls") == 0)
	{
		// Test case 1: A single external command
		// Command: ls -l
		head = new_cmd_node((const char *[]){"ls", "-l", NULL}, false, "/bin/ls");
	}
	else if (ft_strcmp(test_case, "pwd") == 0)
	{
		// Test case 2: A single built-in command
		// Command: echo "hello world"
		head = new_cmd_node((const char *[]){"pwd", NULL}, true, NULL);
	}
	else if (ft_strcmp(test_case, "redir") == 0)
	{
		// Test case 3: Command with redirections
		// Command: cat < infile.txt > outfile.txt
		head = new_cmd_node((const char *[]){"cat", NULL}, false, "/bin/cat");
		add_redir_to_cmd(head, new_redir_node("infile.txt", REDIR_INPUT));
		add_redir_to_cmd(head, new_redir_node("outfile.txt", REDIR_OUTPUT));
	}
	else if (ft_strcmp(test_case, "heredoc") == 0)
	{
		// Test case 4: Command with a heredoc
		// Command: wc -l << EOF
		head = new_cmd_node((const char *[]){"wc", "-l", NULL}, false, "/usr/bin/wc");
		add_redir_to_cmd(head, new_redir_node("EOF", REDIR_HEREDOC));
	}
	else if (ft_strcmp(test_case, "pipe") == 0)
	{
		// Test case 5: A simple pipeline
		// Command: ls | wc -l
		t_cmd *cmd1 = new_cmd_node((const char *[]){"ls", NULL}, false, "/bin/ls");
		t_cmd *cmd2 = new_cmd_node((const char *[]){"wc", "-l", NULL}, false, "/usr/bin/wc");
		cmd1->next = cmd2;
		head = cmd1;
	}
	else if (ft_strcmp(test_case, "complex_pipe") == 0)
	{
		// Test case 6: A more complex pipeline with built-in and redirections
		// Command: cat Makefile | grep CFLAGS | wc -w >> output.txt
		t_cmd *cmd1 = new_cmd_node((const char *[]){"cat", "Makefile", NULL}, false, "/bin/cat");
		t_cmd *cmd2 = new_cmd_node((const char *[]){"grep", "CFLAGS", NULL}, false, "/bin/grep");
		t_cmd *cmd3 = new_cmd_node((const char *[]){"wc", "-w", NULL}, false, "/usr/bin/wc");
		add_redir_to_cmd(cmd3, new_redir_node("output.txt", _REDIR_APPEND));
		cmd1->next = cmd2;
		cmd2->next = cmd3;
		head = cmd1;
	}
	// Add more test cases here as you need them...
	
	return (head);
}
