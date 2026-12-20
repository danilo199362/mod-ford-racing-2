# Play Ford Racing 2 online with Tailscale

Use **Multiplayer → LAN Game** to race with friends over the internet. Tailscale connects the PCs over a private network. You accept an invitation in Tailscale, then join the game with an IP address and a UDP port. There is no in-game invite code.

**Already on the same home network?** Skip Tailscale and use the host PC's local IPv4 address in step 3.

## 1. Get ready on every PC

- Install the [latest public patch](https://github.com/danilo199362/mod-ford-racing-2/releases/latest) on every PC. If you use the [expansion](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest), install its latest release on every PC too. [Installation guide](INSTALL_EN.txt).
- Choose one player to host. Each player installs [Tailscale for Windows](https://tailscale.com/download/windows), signs in with their own account and stays connected while playing. The current [Windows client](https://tailscale.com/docs/install/windows) requires Windows 10 or later on desktop PCs.

## 2. Host a game

1. **Check access before sharing.** Only play with people you trust. Sharing a PC can expose other services on it. Use [Tailscale access rules](https://tailscale.com/docs/features/sharing#sharing-and-access-control-policies) to limit guests to **UDP 27602** on the gaming PC. Check for broader rules that also allow access. Keep Windows Firewall on and allow the game on that port only from the intended peers. [Router port forwarding is usually unnecessary](https://tailscale.com/docs/reference/faq/firewall-ports).
2. Open [Machines](https://console.tailscale.com/admin/machines). Find the PC running the game and choose **… → Share → Copy invite link**. Leave **Reusable link** off. Make a separate link for each friend and send it privately with the PC name. Never post these links publicly.
3. In Ford Racing 2, choose **Multiplayer → LAN Game → Host**. Enter your driver name and keep **UDP Port** at **27602**.
4. For a first race, choose **2 Players** and **No Bots**. Choose your map setting, select **Create Game** and wait for the other driver. When the counter shows **2/2**, select **Continue** to set up the race.

## 3. Join a game

1. Accept the host's [Tailscale share](https://tailscale.com/docs/features/sharing) in your browser. Find the shared PC in **your own** Tailscale device list and copy its IPv4 address. It usually starts with `100.` and can differ from the address the host sees.
2. Choose **Multiplayer → LAN Game → Client**. Enter your driver name and fill in these two fields.

   | Field | What to enter |
   | --- | --- |
   | **Host IP Address** | The shared host PC's Tailscale IPv4, for example `100.85.42.17`. Replace this example with the address you see. |
   | **UDP Port** | `27602`, unless the host chose another port. |

3. Select **Connect**. If you see **Race in Progress**, stay connected for the next race.

## More than two players

The host counts as one driver. Reserve **2–8 human slots** and add bots up to eight cars in total. With four human slots and four bots, two people can start immediately and two more can join later. For eight human drivers, select **8 Players** and **No Bots**.

## If you cannot connect

- Check that both PCs are online in Tailscale, the host has selected **Create Game** and a human slot is free.
- Use the shared PC's IPv4 shown on the client. Avoid the host's public IP and your own Tailscale address.
- Match the game versions and UDP port. If you changed the port, update the host's access rules and firewall too.

When you're finished, the host can [revoke access](https://tailscale.com/docs/features/sharing#revoke-an-invite) from **Machines → Share**. Closing the game alone leaves the share active.
